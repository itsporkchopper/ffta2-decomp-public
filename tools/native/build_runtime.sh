#!/bin/sh
# Link the native game (docs/native/roadmap.md Phase 2): every rewritten
# game object (tools/native/prepare.py --objects), the runtime, the HAL and
# the host, into build/native/ffta2-native.
#   sh tools/native/build_runtime.sh [--faster-battle-animations] [--fast-text]
#       [--skip-cutscenes] [--remember-cursor]
#   sh tools/native/build_runtime.sh --shaders-only
set -e
qol_defines=
shaders_only=0
for option do
  case "$option" in
    --shaders-only)
      shaders_only=1 ;;
    --faster-battle-animations)
      qol_defines="$qol_defines -DFFTA2_BUILD_FASTER_BATTLE_ANIMATIONS=1" ;;
    --fast-text)
      qol_defines="$qol_defines -DFFTA2_BUILD_FAST_TEXT=1" ;;
    --skip-cutscenes)
      qol_defines="$qol_defines -DFFTA2_BUILD_SKIP_CUTSCENES=1" ;;
    --remember-cursor)
      qol_defines="$qol_defines -DFFTA2_BUILD_REMEMBER_CURSOR=1" ;;
    *)
      printf 'Unknown native build option %s\n' "$option" >&2
      exit 2 ;;
  esac
done
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
build=build/native
mkdir -p "$build"
# Preparation and runtime builds share generated files and the object list.
exec 9<"$build"
python3 - 9<&9 <<'PY'
import fcntl

fcntl.flock(9, fcntl.LOCK_EX)
PY
game_objects="$build/obj/objects.txt"
if [ "$shaders_only" -eq 0 ] && [ ! -s "$game_objects" ]; then
  echo "Missing native game object list. Run tools/native/prepare.py --objects." >&2
  exit 1
fi
out="$build/runtime"
mkdir -p "$out"
# SDL compiles the embedded MSL on the Metal device. Concatenating the shared
# header makes the shader independent of the executable's working directory.
shader_stage=$(mktemp -d "$out/.shaders.XXXXXX")
trap 'rm -r "$shader_stage"' EXIT
embed_msl() {
  name=$1
  shift
  {
    printf '#include <metal_stdlib>\nusing namespace metal;\n'
    cat "$@"
  } > "$shader_stage/$name.metal"
  od -An -tu1 -v "$shader_stage/$name.metal" > "$shader_stage/$name.bytes"
  awk -v name="$name" '
    BEGIN {printf "static const unsigned char %s_msl[] = {\n", name}
    {for (i = 1; i <= NF; i++) printf "%s,", $i; print ""}
    END {print "0};"}' "$shader_stage/$name.bytes" > "$shader_stage/${name}_msl.h"
  mv "$shader_stage/$name.metal" "$out/$name.metal"
  mv "$shader_stage/${name}_msl.h" "$out/${name}_msl.h"
}
embed_msl compose port/runtime/gpu_compose.h port/host/compose.metal
if [ -f port/host/raster.metal ]; then
  embed_msl raster port/runtime/gpu3d_raster.h port/host/raster.metal
fi
rm -r "$shader_stage"
trap - EXIT
if [ "$shaders_only" -eq 1 ]; then
  exit 0
fi
# Let clang parse pkg-config's escaping so SDL paths can contain spaces.
pkg-config --cflags sdl3 > "$out/sdl-cflags.rsp"
pkg-config --libs sdl3 > "$out/sdl-libs.rsp"
CFLAGS="-target arm64-apple-macos -std=gnu11 -O1 -g -Wall -Wno-unused-function -Iport/compat -Iport/runtime -Iport/hal -Iport/host -Iport/sound -Iport/ui -Iport/kit -Ibuild/native/gen -I$out $qol_defines"
: > "$out/objects.txt"
for f in port/runtime/*.c port/hal/*.c port/host/*.c port/ui/*.c port/kit/*.c build/native/gen/ds_functions.c port/sound/*.c; do
  case "$f" in 'port/sound/*.c'|'port/ui/*.c'|'port/kit/*.c') continue ;; esac
  o="$out/$(basename "$f" .c).o"
  clang $CFLAGS "@$out/sdl-cflags.rsp" -c "$f" -o "$o"
  echo "$o" >> "$out/objects.txt"
done
clang $CFLAGS "@$out/sdl-cflags.rsp" -fobjc-arc -c port/host/gameplay_overlay.m -o "$out/gameplay_overlay.o"
echo "$out/gameplay_overlay.o" >> "$out/objects.txt"
clang -target arm64-apple-macos -c port/host/context_arm64.S -o "$out/context_arm64.o"
echo "$out/context_arm64.o" >> "$out/objects.txt"
cat "$game_objects" >> "$out/objects.txt"
link_stage=$(mktemp -d "$build/.runtime-link.XXXXXX")
trap 'rm -rf "$link_stage"' EXIT
clang -target arm64-apple-macos -o "$link_stage/ffta2-native" -Wl,-filelist,"$out/objects.txt" \
  -Wl,-headerpad_max_install_names -Wl,-w -framework CoreFoundation -framework AppKit -lz "@$out/sdl-libs.rsp"
python3 - "$link_stage/ffta2-native" "$build/ffta2-native" <<'PY'
import os
import sys

try:
    os.replace(sys.argv[1], sys.argv[2])
except OSError as error:
    sys.exit(f"Could not replace native runtime: {error}")
PY
echo "built $build/ffta2-native"

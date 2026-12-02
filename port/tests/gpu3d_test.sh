#!/bin/sh
# Run the software 3D renderer's depth checks without the game.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
if [ "${1:-}" = --metal ]; then
  sh tools/native/build_runtime.sh --shaders-only
  set -- -DGPU3D_TEST_METAL -Iport/host -Ibuild/native/runtime port/host/raster_metal.c $(pkg-config --cflags --libs sdl3)
else
  set --
fi
clang -target arm64-apple-macos -std=gnu11 -O1 -Wall -fno-common -Iport/runtime -Iport/compat -Ibuild/native/gen \
  -o "$out/gpu3d_test" port/tests/gpu3d_test.c port/runtime/gpu3d.c port/runtime/battle_wide_state.c "$@"
"$out/gpu3d_test"

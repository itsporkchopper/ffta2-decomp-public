#!/bin/sh
# Build the UI kit's standalone tools (port/kit; ROM in, pixels out, no
# game runtime) into build/native/kit/:
#   kit_compose ROM SCENE.kit OUT.png [TICK [SCALE [FRAMES [STEP]]]] [NAME=VALUE ...]   render a scene (animated PNG with FRAMES)
#   kit_catalog ROM OUT_DIR                            dump every asset
#   kit_preview ROM SCENE.kit [NAME=VALUE ...]         live window, reloads on save
# Then: sh tools/native/kit_build.sh catalog   builds and writes the
# catalog to build/native/kit/catalog (game art: never commit it).
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/kit
mkdir -p "$out"
ui="port/ui/dsl.c port/ui/glyphs.c port/ui/art.c port/ui/romfs.c port/ui/canvas.c port/ui/font.c port/ui/text.c"
for tool in kit_compose kit_catalog; do
  clang -target arm64-apple-macos -std=gnu11 -O2 -g -Wall -Wextra -Werror -Iport/ui -Iport/kit \
    -o "$out/$tool" "port/kit/tools/$tool.c" port/kit/*.c $ui -lz
done
# kit_preview needs SDL3 (the runtime's own dependency); skipped without it.
if pkg-config --exists sdl3 2>/dev/null; then
  # shellcheck disable=SC2046
  clang -target arm64-apple-macos -std=gnu11 -O2 -g -Wall -Wextra -Werror -Iport/ui -Iport/kit \
    $(pkg-config --cflags sdl3) -o "$out/kit_preview" port/kit/tools/kit_preview.c port/kit/*.c $ui -lz \
    $(pkg-config --libs sdl3)
else
  echo "kit_build: no sdl3, kit_preview not built" >&2
fi
if [ "$1" = catalog ]; then
  rom=${FFTA2_ROM:-baserom.nds}
  "$out/kit_catalog" "$rom" "$out/catalog"
fi

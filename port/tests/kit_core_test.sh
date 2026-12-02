#!/bin/sh
# Check the UI kit core (port/kit: draw, motion, text, windows, layouts,
# widgets, scenes) under AddressSanitizer. The binary links the kit and
# the ROM-only part of port/ui, nothing of the runtime: that it links is
# the kit's standalone gate. Writes previews under build/native/kit/.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
rom=${FFTA2_ROM:-baserom.nds}
if [ ! -f "$rom" ]; then
  echo "skipped: no ROM"
  exit 0
fi
out=build/native/test
mkdir -p "$out" build/native/kit
clang -target arm64-apple-macos -std=gnu11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/kit \
  -o "$out/kit_core_test" port/tests/kit_core_test.c \
  port/kit/*.c \
  port/ui/dsl.c port/ui/glyphs.c port/ui/art.c port/ui/romfs.c port/ui/canvas.c port/ui/font.c port/ui/text.c -lz
"$out/kit_core_test" "$rom" port/kit/examples build/native/kit

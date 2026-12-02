#!/bin/sh
# Check the one-screen settings screen (port/ui/settings.c) and the glyph
# sets it draws with, under AddressSanitizer; with the ROM, write previews
# to build/native/onescreen/ (settings-*.png, glyphs.png).
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out" build/native/onescreen
clang -target arm64-apple-macos -std=c11 -O1 -g -Wall -fsanitize=address,undefined -Iport/ui -Iport/runtime \
  -o "$out/settings_test" port/tests/settings_test.c port/ui/settings.c port/ui/widgets.c port/ui/motion.c port/ui/glyphs.c \
  port/ui/strings.c port/ui/font.c port/ui/text.c port/ui/art.c port/ui/romfs.c port/ui/canvas.c \
  port/runtime/gameplay_options.c -lz
rom=${FFTA2_ROM:-baserom.nds}
if [ -f "$rom" ]; then
  "$out/settings_test" "$rom" build/native/onescreen
else
  "$out/settings_test"
fi

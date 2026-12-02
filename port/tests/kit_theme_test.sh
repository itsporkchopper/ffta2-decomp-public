#!/bin/sh
# Check the UI kit themes under AddressSanitizer and write a sheet of them
# to build/native/kit/themes.png. The record checks need no ROM.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
rom=${FFTA2_ROM:-baserom.nds}
out=build/native/test
mkdir -p "$out" build/native/kit
clang -target arm64-apple-macos -std=gnu11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/kit \
  -o "$out/kit_theme_test" port/tests/kit_theme_test.c \
  port/kit/kit.c port/kit/kit_draw.c port/kit/kit_anim.c port/kit/kit_text.c port/kit/kit_window.c \
  port/kit/kit_layout.c port/kit/kit_widgets.c port/kit/kit_screen.c port/kit/kit_theme.c \
  port/ui/dsl.c port/ui/glyphs.c port/ui/art.c port/ui/romfs.c port/ui/canvas.c port/ui/font.c port/ui/text.c -lz
if [ -f "$rom" ]; then
  "$out/kit_theme_test" "$rom" build/native/kit
else
  "$out/kit_theme_test"
fi

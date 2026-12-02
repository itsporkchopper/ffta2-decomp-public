#!/bin/sh
# Check the text-window reader, renderer and input (port/ui/textwin.c)
# against synthetic windows in a fake RAM, under AddressSanitizer and
# UBSan. The render checks use the ROM's font and art; without a ROM they
# are skipped.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
rom=${FFTA2_ROM:-baserom.nds}
out=build/native/test
mkdir -p "$out"
clang -target arm64-apple-macos -std=c11 -O1 -g -Wall -Wextra -Wno-unused-parameter -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/runtime \
  -o "$out/textwin_test" port/tests/textwin_test.c port/ui/textwin.c port/ui/widgets.c port/ui/motion.c port/ui/glyphs.c port/ui/art.c \
  port/ui/font.c port/ui/text.c port/ui/romfs.c port/ui/canvas.c port/ui/input.c port/ui/present_fit.c -lz
if [ -f "$rom" ]; then
  "$out/textwin_test" "$rom"
else
  "$out/textwin_test"
fi

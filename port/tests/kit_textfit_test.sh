#!/bin/sh
# Check fitted text (ellipsis, marquee) under AddressSanitizer. The
# marquee clock checks need no ROM.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
rom=${FFTA2_ROM:-baserom.nds}
out=build/native/test
mkdir -p "$out"
clang -target arm64-apple-macos -std=gnu11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/kit \
  -o "$out/kit_textfit_test" port/tests/kit_textfit_test.c \
  port/kit/kit.c port/kit/kit_draw.c port/kit/kit_anim.c port/kit/kit_text.c port/kit/kit_textfit.c \
  port/ui/dsl.c port/ui/glyphs.c port/ui/art.c port/ui/romfs.c port/ui/canvas.c port/ui/font.c port/ui/text.c -lz
if [ -f "$rom" ]; then
  "$out/kit_textfit_test" "$rom"
else
  "$out/kit_textfit_test"
fi

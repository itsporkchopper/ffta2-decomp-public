#!/bin/sh
# Check scene templates (variables, expressions) and the animated PNG
# recorder under AddressSanitizer. The template and recorder checks need
# no ROM; the animated example is drawn when one is present.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
rom=${FFTA2_ROM:-baserom.nds}
out=build/native/test
mkdir -p "$out" build/native/kit
clang -target arm64-apple-macos -std=gnu11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/kit \
  -o "$out/kit_template_test" port/tests/kit_template_test.c \
  port/kit/*.c \
  port/ui/dsl.c port/ui/glyphs.c port/ui/art.c port/ui/romfs.c port/ui/canvas.c port/ui/font.c port/ui/text.c -lz
if [ -f "$rom" ]; then
  "$out/kit_template_test" build/native/kit "$rom" port/kit/examples
else
  "$out/kit_template_test" build/native/kit
fi

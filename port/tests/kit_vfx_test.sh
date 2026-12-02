#!/bin/sh
# Check the UI kit's visual effects and dressed sprites under
# AddressSanitizer. The light, particle and motion checks need no ROM; the
# pop-up numbers and the actor use FFTA2_ROM or baserom.nds when present.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out" build/native/kit
clang -target arm64-apple-macos -std=gnu11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/kit \
  -o "$out/kit_vfx_test" port/tests/kit_vfx_test.c port/kit/*.c \
  port/ui/romfs.c port/ui/canvas.c port/ui/font.c port/ui/text.c port/ui/art.c port/ui/dsl.c port/ui/glyphs.c -lz
rom=${FFTA2_ROM:-baserom.nds}
if [ -f "$rom" ]; then
  "$out/kit_vfx_test" "$rom" build/native/kit
else
  "$out/kit_vfx_test"
fi

#!/bin/sh
# Check the kit pieces ported from the one-screen UI (port/ui) under
# AddressSanitizer: kit_hit, keyed motion, the soft edge extension and the
# paper need no ROM; the text, buttons, rebox, status strip, dialogue,
# per-glyph text, face crop and scene commands use FFTA2_ROM or baserom.nds
# when present, which also writes build/native/kit/pieces.png.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out" build/native/kit
clang -target arm64-apple-macos -std=gnu11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/kit \
  -o "$out/kit_pieces_test" port/tests/kit_pieces_test.c port/kit/*.c \
  port/ui/romfs.c port/ui/canvas.c port/ui/font.c port/ui/text.c port/ui/art.c port/ui/dsl.c port/ui/glyphs.c -lz
rom=${FFTA2_ROM:-baserom.nds}
if [ -f "$rom" ]; then
  "$out/kit_pieces_test" "$rom" build/native/kit
else
  "$out/kit_pieces_test"
fi

#!/bin/sh
# Check the UI kit's stateful layer (port/kit/kit_ui: input, menus, window
# state, tweens, typewriter, counters, the window stack, focus) under
# AddressSanitizer. The state checks need no ROM and always run; the
# drawing checks run when the ROM is there.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
rom=${FFTA2_ROM:-baserom.nds}
out=build/native/test
mkdir -p "$out"
clang -target arm64-apple-macos -std=gnu11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/kit \
  -o "$out/kit_ui_test" port/tests/kit_ui_test.c \
  port/kit/*.c \
  port/ui/dsl.c port/ui/glyphs.c port/ui/art.c port/ui/romfs.c port/ui/canvas.c port/ui/font.c port/ui/text.c -lz
if [ -f "$rom" ]; then
  "$out/kit_ui_test" "$rom"
else
  echo "no ROM: drawing checks skipped"
  "$out/kit_ui_test"
fi

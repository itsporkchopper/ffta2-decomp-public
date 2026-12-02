#!/bin/sh
# Check the kit's unit sprites (port/kit/kit_sprite.c) against
# tools/native/kit_sprite_oracle.py under AddressSanitizer, and write
# preview sheets (build/native/kit/kit_sprite_preview_*.png).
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
python3 -B tools/native/kit_sprite_oracle.py "$rom" "$out/kit_sprite"
clang -target arm64-apple-macos -std=c11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
  -Iport/kit -Iport/ui -o "$out/kit_sprite_test" port/tests/kit_sprite_test.c port/kit/kit_sprite.c \
  port/kit/kit.c port/kit/kit_draw.c port/ui/romfs.c port/ui/canvas.c port/ui/font.c port/ui/art.c port/ui/dsl.c \
  port/ui/text.c -lz
"$out/kit_sprite_test" "$out/kit_sprite" "$rom" build/native/kit

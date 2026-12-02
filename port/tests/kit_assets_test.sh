#!/bin/sh
# Check the kit's asset catalog (port/kit/kit_assets.c) against
# tools/native/kit_assets_oracle.py under AddressSanitizer: every UI
# texture, bank, rect and name, every .tex, world map picture and patch,
# palette file, SpriteFrame frame and count; then bad arguments, then the
# same ROM with files shortened in pc.idx.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
rom=${FFTA2_ROM:-baserom.nds}
if [ ! -f "$rom" ]; then
  echo "skipped: no ROM"
  exit 0
fi
out=build/native/test
mkdir -p "$out"
python3 -B tools/native/kit_assets_oracle.py "$rom" "$out/kit_assets.txt"
clang -target arm64-apple-macos -std=c11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/kit -o "$out/kit_assets_test" \
  port/tests/kit_assets_test.c port/kit/kit_assets.c port/kit/kit.c port/kit/kit_draw.c \
  port/ui/art.c port/ui/romfs.c port/ui/canvas.c port/ui/font.c port/ui/text.c port/ui/dsl.c -lz
"$out/kit_assets_test" "$out/kit_assets.txt" "$rom"
"$out/kit_assets_test" "$out/kit_assets.txt" "$rom" truncate

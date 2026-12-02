#!/bin/sh
# Check the kit's sub-screen menu graphics (port/kit/kit_nc.c) against
# tools/native/kit_nc_oracle.py under AddressSanitizer and UBSan, and write
# preview sheets (build/native/kit/nc-scenes.png, nc-sprites.png).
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
python3 -B tools/native/kit_nc_oracle.py "$rom" "$out/kit_nc"
clang -target arm64-apple-macos -std=c11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/kit \
  -o "$out/kit_nc_test" port/tests/kit_nc_test.c port/kit/kit_nc.c port/kit/kit.c port/kit/kit_draw.c \
  port/ui/romfs.c port/ui/canvas.c port/ui/font.c -lz
"$out/kit_nc_test" --truncated "$rom"
"$out/kit_nc_test" "$out/kit_nc" "$rom" build/native/kit

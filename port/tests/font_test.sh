#!/bin/sh
# Check the font and text code (port/ui/font.c, port/ui/text.c) against
# tools/ffta2font.py and tools/ffta2text.py, under AddressSanitizer.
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
python3 -B tools/native/font_oracle.py "$rom" "$out/font"
clang -target arm64-apple-macos -std=c11 -O1 -g -Wall -fsanitize=address,undefined -Iport/ui \
  -o "$out/font_test" port/tests/font_test.c port/ui/font.c port/ui/text.c port/ui/romfs.c port/ui/canvas.c -lz
"$out/font_test" "$out/font" "$rom"

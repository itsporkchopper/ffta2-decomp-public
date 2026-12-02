#!/bin/sh
# Check the art loader (port/ui/art.c) against tools/native/art_oracle.py
# under AddressSanitizer, and write a preview canvas
# (build/native/onescreen/art-preview.png).
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
rom=${FFTA2_ROM:-baserom.nds}
if [ ! -f "$rom" ]; then
  echo "skipped: no ROM"
  exit 0
fi
out=build/native/test
mkdir -p "$out" build/native/onescreen
python3 -B tools/native/art_oracle.py "$rom" "$out/art"
clang -target arm64-apple-macos -std=c11 -O1 -g -Wall -fsanitize=address,undefined -Iport/ui \
  -o "$out/art_test" port/tests/art_test.c port/ui/art.c port/ui/romfs.c port/ui/canvas.c -lz
"$out/art_test" "$out/art" "$rom" build/native/onescreen/art-preview.png

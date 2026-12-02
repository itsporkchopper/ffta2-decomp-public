#!/bin/sh
# Check the ROM reader (port/ui/romfs.c) against tools/ffta2fs.py, and on
# truncated and corrupted images under AddressSanitizer.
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
python3 -B tools/native/romfs_oracle.py "$rom" "$out/romfs.tsv"
clang -target arm64-apple-macos -std=c11 -O1 -g -Wall -fsanitize=address,undefined -Iport/ui \
  -o "$out/romfs_test" port/tests/romfs_test.c port/ui/romfs.c
"$out/romfs_test" "$out/romfs.tsv" "$rom"

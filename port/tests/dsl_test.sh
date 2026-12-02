#!/bin/sh
# Check the DSL layout reader (port/ui/dsl.c), art.c's palette and
# rectangle accessors and the shop view's layout art against
# tools/native/dsl_oracle.py under AddressSanitizer and UBSan, and write a
# preview canvas (build/native/onescreen/dsl-preview.png).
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
python3 -B tools/native/dsl_oracle.py "$rom" "$out/dsl"
clang -target arm64-apple-macos -std=c11 -O1 -g -Wall -Werror -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui \
  -o "$out/dsl_test" port/tests/dsl_test.c port/ui/dsl.c port/ui/art.c port/ui/romfs.c port/ui/canvas.c \
  port/ui/view_shop.c port/ui/item_info.c port/ui/strings.c -lz
"$out/dsl_test" "$out/dsl" "$rom" build/native/onescreen/dsl-preview.png

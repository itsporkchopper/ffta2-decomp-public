#!/bin/sh
# Check the display-instance module (port/kit/kit_display.c) against
# tools/native/kit_display_oracle.py under AddressSanitizer and
# UndefinedBehaviorSanitizer, and write preview sheets
# (build/native/kit/display-banners.png, display-indicators.png,
# display-banners-canvas.png).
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
python3 -B tools/native/kit_display_oracle.py "$rom" "$out/kit_display_oracle.txt" us de
clang -target arm64-apple-macos -std=c11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/kit \
  -o "$out/kit_display_test" port/tests/kit_display_test.c port/kit/kit_display.c port/kit/kit.c \
  port/kit/kit_draw.c port/kit/kit_anim.c port/ui/romfs.c port/ui/canvas.c port/ui/font.c -lz
"$out/kit_display_test" "$out/kit_display_oracle.txt" "$rom" build/native/kit

#!/bin/sh
# Check under AddressSanitizer that the files no game path or kit name list
# reaches still load through the kit (port/tests/kit_reach_test.c). Needs
# FFTA2_ROM or baserom.nds; without one it says so and passes.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
rom=${FFTA2_ROM:-baserom.nds}
if [ ! -f "$rom" ]; then
  echo "no ROM ($rom), skipped"
  echo "kit_reach_test: 0 checks, 0 failures"
  exit 0
fi
clang -target arm64-apple-macos -std=gnu11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/kit \
  -o "$out/kit_reach_test" port/tests/kit_reach_test.c port/kit/*.c \
  port/ui/romfs.c port/ui/canvas.c port/ui/font.c port/ui/text.c port/ui/art.c port/ui/dsl.c port/ui/glyphs.c -lz
"$out/kit_reach_test" "$rom"

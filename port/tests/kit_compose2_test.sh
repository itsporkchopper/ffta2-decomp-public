#!/bin/sh
# Check the scene format's battle map and effect pictures (image maptex,
# efxtex, efxsprite, efxoam, efxbg) and game text sources (event=, book=)
# under AddressSanitizer and UBSan: each against its direct C call, bad
# arguments, the clip, the decoded-picture cache's reuse and bounds, and a
# second kit_open (port/tests/kit_compose2_test.c). Needs FFTA2_ROM or
# baserom.nds; without one it says so and passes.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
clang -target arm64-apple-macos -std=gnu11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/kit \
  -o "$out/kit_compose2_test" port/tests/kit_compose2_test.c port/kit/*.c \
  port/ui/romfs.c port/ui/canvas.c port/ui/font.c port/ui/text.c port/ui/art.c port/ui/dsl.c port/ui/glyphs.c -lz
rom=${FFTA2_ROM:-baserom.nds}
if [ -f "$rom" ]; then
  "$out/kit_compose2_test" "$rom"
else
  "$out/kit_compose2_test"
fi

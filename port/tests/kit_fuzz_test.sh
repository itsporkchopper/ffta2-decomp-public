#!/bin/sh
# Robustness suite for the UI kit (port/kit) under AddressSanitizer and
# UBSan: scene parser fuzz, adversarial geometry for every primitive, bad
# indices for every asset accessor, mutated ROM files, language switching,
# and truncated / corrupted / missing ROM images in child processes. Fixed
# seed: every run is the same. Set KIT_FUZZ_ONLY=<section name part> to
# run one section.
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
clang -target arm64-apple-macos -std=gnu11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/kit \
  -o "$out/kit_fuzz_test" port/tests/kit_fuzz_test.c \
  port/kit/*.c \
  port/ui/dsl.c port/ui/glyphs.c port/ui/art.c port/ui/romfs.c port/ui/canvas.c port/ui/font.c port/ui/text.c -lz
"$root/$out/kit_fuzz_test" "$rom" port/kit/examples

#!/bin/sh
# Check the UI kit screen effects under AddressSanitizer. No ROM needed.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out" build/native/kit
clang -target arm64-apple-macos -std=gnu11 -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/kit \
  -o "$out/kit_fx_test" port/tests/kit_fx_test.c port/kit/kit_fx.c port/kit/kit_draw.c port/ui/canvas.c -lz
"$out/kit_fx_test" build/native/kit

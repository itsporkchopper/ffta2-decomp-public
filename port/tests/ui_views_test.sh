#!/bin/sh
# Check the one-screen UI's scene, lifting, input and view code.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
CC="clang -target arm64-apple-macos -std=c11 -O1 -g -Wall -fsanitize=address,undefined -Iport/ui -Iport/runtime"
$CC -o "$out/lift_test" port/tests/lift_test.c port/ui/lift.c port/ui/canvas.c -lz
"$out/lift_test"
$CC -o "$out/input_test" port/tests/input_test.c port/ui/input.c port/ui/present_fit.c
"$out/input_test"
$CC -o "$out/glyph_test" port/tests/glyph_test.c port/ui/glyphs.c
"$out/glyph_test"

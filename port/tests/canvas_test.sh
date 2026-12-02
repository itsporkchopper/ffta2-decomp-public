#!/bin/sh
# Check the one-screen UI canvas.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
clang -target arm64-apple-macos -std=c11 -O1 -g -Wall -fsanitize=address,undefined -Iport/ui \
  -o "$out/canvas_test" port/tests/canvas_test.c port/ui/canvas.c -lz
"$out/canvas_test" "$out/canvas_test.png"

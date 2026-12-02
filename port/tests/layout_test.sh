#!/bin/sh
# Check the screen rectangles and inverse touch transform.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
clang -target arm64-apple-macos -std=c11 -O1 -Wall -Iport/runtime \
  -o "$out/layout_test" port/tests/layout_test.c port/runtime/layout.c
"$out/layout_test"

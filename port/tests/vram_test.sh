#!/bin/sh
# VRAM bank model test (port/tests/vram_test.c).   sh port/tests/vram_test.sh
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
clang -target arm64-apple-macos -std=gnu11 -O1 -g -Wall -Iport/compat -Iport/runtime -Ibuild/native/gen -o "$out/vram_test" \
  port/tests/vram_test.c port/runtime/vram.c port/runtime/window.c port/runtime/diag.c
"$out/vram_test"

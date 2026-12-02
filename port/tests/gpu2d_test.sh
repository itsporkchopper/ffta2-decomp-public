#!/bin/sh
# Run the software 2D renderer's scanline checks without the game.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
clang -target arm64-apple-macos -std=gnu11 -O1 -Wall -fno-common -Iport/runtime -Iport/compat -Ibuild/native/gen \
  -o "$out/gpu2d_test" port/tests/gpu2d_test.c port/runtime/gpu2d.c port/runtime/gpu3d.c port/runtime/battle_wide_state.c \
  port/runtime/vram.c port/runtime/window.c port/runtime/diag.c
"$out/gpu2d_test"

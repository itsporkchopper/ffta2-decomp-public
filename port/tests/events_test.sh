#!/bin/sh
# Exercise the LCD and DMA events with real registers and renderer state.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
clang -target arm64-apple-macos -std=gnu11 -O1 -Wall -fno-common -Iport/runtime -Iport/compat -Iport/sound -Ibuild/native/gen \
  -o "$out/events_test" port/tests/events_test.c port/runtime/events.c port/runtime/io.c port/runtime/io_math.c \
  port/runtime/card.c port/runtime/arm7.c port/runtime/file_store.c port/runtime/gpu2d.c port/runtime/gpu3d.c port/runtime/battle_wide_state.c \
  port/runtime/vram.c port/runtime/window.c port/runtime/diag.c port/sound/*.c
"$out/events_test"

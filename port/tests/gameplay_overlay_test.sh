#!/bin/sh
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
clang -std=gnu11 -O1 -Wall -fobjc-arc -Iport/runtime -Iport/host -Iport/compat \
  -Ibuild/native/gen $(pkg-config --cflags sdl3) -o "$out/gameplay_overlay_test" \
  port/tests/gameplay_overlay_test.m port/host/gameplay_overlay.m port/runtime/gameplay_options.c \
  port/host/launcher_sdl.c port/runtime/file_store.c -framework AppKit -framework CoreFoundation $(pkg-config --libs sdl3)
"$out/gameplay_overlay_test"

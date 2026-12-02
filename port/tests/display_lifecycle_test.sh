#!/bin/sh
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
sh tools/native/build_runtime.sh --shaders-only
pkg-config --cflags sdl3 > "$out/display-test-cflags.rsp"
pkg-config --libs sdl3 > "$out/display-test-libs.rsp"
clang -target arm64-apple-macos -std=gnu11 -O1 -Wall -Wl,-dead_strip \
  -Iport/runtime -Iport/compat -Iport/hal -Iport/host -Iport/ui -Ibuild/native/gen -Ibuild/native/runtime \
  "@$out/display-test-cflags.rsp" -o "$out/display_lifecycle_test" \
  port/tests/display_lifecycle_test.c port/host/gamepad_sdl.c port/host/keyboard_sdl.c port/host/mouse_touch_sdl.c \
  port/host/present_metal.c port/host/raster_metal.c port/runtime/file_store.c port/runtime/layout.c \
  "@$out/display-test-libs.rsp"
"$out/display_lifecycle_test"

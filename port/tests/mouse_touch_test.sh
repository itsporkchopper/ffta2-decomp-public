#!/bin/sh
# Replay queued SDL mouse events without opening a window.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
pkg-config --cflags --libs sdl3 > "$out/mouse-touch-test-sdl.rsp"
clang -std=c11 -Wall -Wextra -Werror -Iport/host -Iport/runtime \
  port/tests/mouse_touch_test.c port/host/mouse_touch_sdl.c port/runtime/layout.c \
  "@$out/mouse-touch-test-sdl.rsp" -o "$out/mouse_touch_test"
"$out/mouse_touch_test"

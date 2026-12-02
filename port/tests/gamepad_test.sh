#!/bin/sh
# Exercise the SDL gamepad adapter with a virtual controller.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
pkg-config --cflags --libs sdl3 > "$out/gamepad-test-sdl.rsp"
clang -std=c11 -Wall -Wextra -Werror -Iport/host \
  port/tests/gamepad_test.c port/host/gamepad_sdl.c "@$out/gamepad-test-sdl.rsp" -o "$out/gamepad_test"
"$out/gamepad_test"

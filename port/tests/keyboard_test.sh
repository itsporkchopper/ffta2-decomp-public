#!/bin/sh
# Exercise SDL key bindings without a window or GPU.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
pkg-config --cflags sdl3 > "$out/keyboard-test-cflags.rsp"
clang -std=c11 -Wall -Wextra -Werror -Iport/host "@$out/keyboard-test-cflags.rsp" \
  port/tests/keyboard_test.c port/host/keyboard_sdl.c -o "$out/keyboard_test"
"$out/keyboard_test"

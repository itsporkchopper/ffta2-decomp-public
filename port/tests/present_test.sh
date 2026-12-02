#!/bin/sh
# Exercise the window's Metal panel filter without opening a window.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
sh tools/native/build_runtime.sh --shaders-only
clang -target arm64-apple-macos -std=c11 -O1 -Wall -Iport/runtime -Iport/host -Ibuild/native/runtime \
  -o "$out/present_test" port/tests/present_test.c port/host/present_metal.c $(pkg-config --cflags --libs sdl3)
"$out/present_test"

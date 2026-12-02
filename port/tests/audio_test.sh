#!/bin/sh
# Exercise audio recovery with SDL's dummy driver and generated samples.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
pkg-config --cflags sdl3 > "$out/audio-test-cflags.rsp"
pkg-config --libs sdl3 > "$out/audio-test-libs.rsp"
clang -std=c11 -Wall -Wextra -Werror -Iport/host -Iport/sound \
  "@$out/audio-test-cflags.rsp" port/tests/audio_test.c \
  "@$out/audio-test-libs.rsp" -o "$out/audio_test"
"$out/audio_test"

#!/bin/sh
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
clang -target arm64-apple-macos -std=gnu11 -O1 -Wall -Wextra -Werror \
  -Iport/runtime -Iport/compat -Iport/sound -Ibuild/native/gen -o "$out/wave_test" \
  port/tests/wave_test.c port/sound/spu.c port/sound/channels.c port/sound/mix_ds.c port/runtime/file_store.c
"$out/wave_test"

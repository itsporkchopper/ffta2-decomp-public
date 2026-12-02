#!/bin/sh
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
clang -target arm64-apple-macos -std=gnu11 -O1 -Wall -Wl,-dead_strip \
  -Iport/runtime -Iport/compat -Ibuild/native/gen -o "$out/card_gates_test" port/tests/card_gates_test.c port/runtime/file_store.c
"$out/card_gates_test"

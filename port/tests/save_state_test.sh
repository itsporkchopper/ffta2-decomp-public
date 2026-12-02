#!/bin/sh
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
clang -std=gnu11 -O1 -Wall -Wextra -Werror -Iport/runtime -o "$out/save_state_test" \
  port/tests/save_state_test.c port/runtime/save_state.c port/runtime/file_store.c -framework CoreFoundation
"$out/save_state_test"

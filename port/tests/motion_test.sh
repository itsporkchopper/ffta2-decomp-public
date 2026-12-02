#!/bin/sh
# port/ui/motion.c under AddressSanitizer.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
clang -target arm64-apple-macos -std=c11 -O1 -g -Wall -fsanitize=address,undefined -Iport/ui \
  -o "$out/motion_test" port/tests/motion_test.c port/ui/motion.c
"$out/motion_test"

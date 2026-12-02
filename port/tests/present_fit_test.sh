#!/bin/sh
# Check where the one-screen canvas lands in windows of any size.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
clang -target arm64-apple-macos -std=c11 -O1 -g -Wall -fsanitize=address,undefined -Iport/ui \
  -o "$out/present_fit_test" port/tests/present_fit_test.c port/ui/present_fit.c
"$out/present_fit_test"

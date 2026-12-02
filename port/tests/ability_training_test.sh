#!/bin/sh
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
clang -target arm64-apple-macos -std=c11 -O1 -Wall -Iport/runtime -Iport/compat -Ibuild/native/gen \
  -o "$out/ability_training_test" port/tests/ability_training_test.c port/runtime/ability_training.c
"$out/ability_training_test"

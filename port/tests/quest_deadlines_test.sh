#!/bin/sh
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
clang -target arm64-apple-macos -std=c11 -O1 -Wall -Iport/runtime -Iport/compat -Ibuild/native/gen \
  -o "$out/quest_deadlines_test" port/tests/quest_deadlines_test.c port/runtime/quest_deadlines.c
for rules in stock deadlines retries both; do
  "$out/quest_deadlines_test" "$rules"
done

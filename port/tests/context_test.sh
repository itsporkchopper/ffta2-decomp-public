#!/bin/sh
# context_call_apart and context_create_top (port/host/context.h) on the
# real window and arm64 switch.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
clang -target arm64-apple-macos -std=gnu11 -O1 -g -Wall -Iport/host -Iport/runtime -Iport/compat -Ibuild/native/gen \
  -o "$out/context_test" port/tests/context_test.c port/host/context.c port/runtime/window.c \
  port/host/context_arm64.S
"$out/context_test"

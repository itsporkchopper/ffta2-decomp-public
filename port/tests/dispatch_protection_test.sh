#!/bin/sh
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
out=build/native/test
mkdir -p "$out"
clang -target arm64-apple-macos -std=c11 -O1 -Wall -Iport/runtime -Iport/compat -Ibuild/native/gen \
  -o "$out/dispatch_protection_test" port/tests/dispatch_protection_test.c port/runtime/party_menu_qol.c
"$out/dispatch_protection_test"

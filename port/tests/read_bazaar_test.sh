#!/bin/sh
# Check the bazaar reader (port/ui/read_bazaar.c) against RAM dumps of the
# bazaar fixture, under AddressSanitizer and UBSan. The dumps are game
# data: tools/native/onescreen_goldens.sh writes them (the bazaar
# fixture's ds run); without them the test says SKIPPED.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
dumps=${BAZAAR_DUMPS:-build/native/onescreen/goldens-run/bazaar-ds}
out=build/native/test
mkdir -p "$out"
clang -target arm64-apple-macos -std=c11 -O1 -g -Wall -Wextra -Wno-unused-parameter -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/runtime -Iport/compat -Ibuild/native/gen \
  -o "$out/read_bazaar_test" port/tests/read_bazaar_test.c port/ui/read_bazaar.c port/ui/ram.c
"$out/read_bazaar_test" "$dumps" "$@"

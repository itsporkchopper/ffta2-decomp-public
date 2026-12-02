#!/bin/sh
# Check the auction reader (port/ui/read_auction.c) against RAM dumps of the
# auction fixture, under AddressSanitizer and UBSan. The dumps are game
# data: tools/native/onescreen_goldens.sh writes them (the auction and
# auction-rounds, auction-items and auction-exits fixtures' ds runs); without them the test says SKIPPED.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
dumps=${AUCTION_DUMPS:-build/native/onescreen/goldens-run/auction-ds}
rounds=${AUCTION_ROUNDS_DUMPS:-build/native/onescreen/goldens-run/auction-rounds-ds}
items=${AUCTION_ITEMS_DUMPS:-build/native/onescreen/goldens-run/auction-items-ds}
exits=${AUCTION_EXITS_DUMPS:-build/native/onescreen/goldens-run/auction-exits-ds}
out=build/native/test
mkdir -p "$out"
clang -target arm64-apple-macos -std=c11 -O1 -g -Wall -Wextra -Wno-unused-parameter -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/runtime -Iport/compat -Ibuild/native/gen \
  -o "$out/read_auction_test" port/tests/read_auction_test.c port/ui/read_auction.c port/ui/ram.c
"$out/read_auction_test" "$dumps" "$rounds" "$items" "$exits" "$@"

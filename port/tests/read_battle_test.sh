#!/bin/sh
# Check the battle reader (port/ui/read_battle.c) against RAM dumps of the
# quest movie's first battle, under AddressSanitizer and UBSan. The dumps
# are game data: tools/native/onescreen_goldens.sh writes them (the battle
# fixture's ds run); without them the test says SKIPPED.
set -e
# ram.c (the real ui_roots_only) needs a native build's generated headers
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
dumps=${BATTLE_DUMPS:-build/native/onescreen/goldens-run/battle-ds}
out=build/native/test
mkdir -p "$out"
clang -target arm64-apple-macos -std=c11 -O1 -g -Wall -Wextra -Wno-unused-parameter -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/runtime -Iport/compat -Ibuild/native/gen \
  -o "$out/read_battle_test" port/tests/read_battle_test.c port/ui/read_battle.c port/ui/ram.c port/ui/textwin.c port/ui/widgets.c port/ui/motion.c port/ui/glyphs.c port/ui/art.c port/ui/font.c port/ui/text.c port/ui/romfs.c port/ui/canvas.c port/ui/input.c port/ui/present_fit.c -lz
"$out/read_battle_test" "$dumps" "$@"

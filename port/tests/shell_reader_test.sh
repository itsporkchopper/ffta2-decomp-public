#!/bin/sh
# Check the shell and story readers of the one-screen moments between
# scenes (port/ui/read_shell.c, read_story.c, scene.c) against RAM dumps of
# the gated quest movie (as tools/native/onescreen_check.sh runs it) and of
# the Belias replay (tools/native/onescreen/fixtures.tsv "scion"), under
# AddressSanitizer and UBSan. The dumps (game memory: build/ only) are made
# on first use with build/native/ffta2-native.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
rom=${FFTA2_ROM:-baserom.nds}
out=build/native/test
replay=${REPLAY_DIR:-$(cd "$(git rev-parse --git-common-dir)/.." && pwd)/build/native}
quest=build/native/onescreen/reader-dumps/shell-quest
scion=build/native/onescreen/reader-dumps/shell-scion
mkdir -p "$out" "$quest" "$scion"
if [ ! -f "$quest/ram-45260.bin" ]; then
  grep -v ' shot ' "$replay/quest.counter.script" > "$quest/script"
  set --
  for f in 1999 2001 39763 40200 40640 40700 41044 45260; do set -- "$@" --ram-dump "$f:$quest/ram-$f.bin"; done
  IO_GUARD_QUIET=1 FFTA2_VBLANK_BASE=20 build/native/ffta2-native --rom "$rom" --script "$quest/script" --by-counter \
    --card-gates "$replay/quest.cardgates" --frames 45261 --save "$quest/game.sav" --screens ds "$@" > "$quest/log" 2>&1
fi
if [ ! -f "$scion/ram-23300.bin" ]; then
  set --
  for f in 22400 22506 22700 23081 23300; do set -- "$@" --ram-dump "$f:$scion/ram-$f.bin"; done
  IO_GUARD_QUIET=1 FFTA2_VBLANK_BASE=20 build/native/ffta2-native --rom "$rom" \
    --script build/native/onescreen/fixtures/scion/belias.script --by-counter \
    --card-gates "$replay/quest.cardgates" --frames 23301 --save "$scion/game.sav" --screens ds "$@" > "$scion/log" 2>&1
fi
clang -target arm64-apple-macos -std=c11 -O1 -g -Wall -Wextra -Wno-unused-parameter -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/runtime -Iport/compat -Ibuild/native/gen \
  -o "$out/shell_reader_test" port/tests/shell_reader_test.c port/ui/read_shell.c port/ui/read_story.c \
  port/ui/scene.c port/ui/ram.c
"$out/shell_reader_test" "$quest" "$scion"

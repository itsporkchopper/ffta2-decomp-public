#!/bin/sh
# Check the Travel and Clan hub readers (port/ui/read_travel.c,
# read_clan.c) against RAM dumps of the stock-map-quests clan-menu fixture
# (tools/native/onescreen/fixtures.tsv "travel") and of the pub, under AddressSanitizer
# and UBSan. The dumps (game memory: build/ only) are made on first use
# with build/native/ffta2-native; the text checks need the ROM.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
rom=${FFTA2_ROM:-baserom.nds}
out=build/native/test
dumps=build/native/onescreen/reader-dumps/travel
fix=build/native/onescreen/fixtures/redesign/stock-map-quests
mkdir -p "$out" "$dumps"
if [ ! -f "$dumps/ram-5150.bin" ]; then
  cp "$fix/clan-menu.sav" "$dumps/game.sav"
  set --
  for f in 3000 3400 3720 4200 4400 4600 5150; do set -- "$@" --ram-dump "$f:$dumps/ram-$f.bin"; done
  build/native/ffta2-native --rom "$rom" --save "$dumps/game.sav" --script "$fix/clan-menu.script" \
    --frames 5160 --screens ds "$@" > "$dumps/log" 2>&1
fi
clang -target arm64-apple-macos -std=c11 -O1 -g -Wall -Wextra -Wno-unused-parameter -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/runtime -Iport/compat -Ibuild/native/gen \
  -o "$out/travel_reader_test" port/tests/travel_reader_test.c port/ui/read_travel.c port/ui/read_clan.c port/ui/read_dispatch.c port/ui/read_report.c port/ui/read_mapfx.c port/ui/efx_art.c \
  port/ui/read_pub.c port/ui/read_battle.c port/ui/ram.c port/ui/romfs.c port/ui/text.c port/ui/textwin.c \
  port/ui/widgets.c port/ui/glyphs.c port/ui/motion.c port/ui/art.c port/ui/font.c port/ui/canvas.c port/ui/input.c port/ui/present_fit.c -lz
# the pub: main-RAM dumps of the gated quest movie's pub (counter ~47835),
# kept with the redesign's quest-journal fixtures
pub=build/native/onescreen/fixtures/redesign/quest-journal
# the quest movie's pub and result popup: physical frames of the gated
# quest movie (as tools/native/onescreen_check.sh runs it), made on first
# use from the main checkout's replay files
movie=build/native/onescreen/reader-dumps/pub
if [ ! -f "$movie/ram-52200.bin" ]; then
  replay=${REPLAY_DIR:-$(cd "$(git rev-parse --git-common-dir)/.." && pwd)/build/native}
  mkdir -p "$movie"
  grep -v ' shot ' "$replay/quest.counter.script" > "$movie/script"
  set --
  for f in 40000 50200 51320 51360 51450 52000 52200; do set -- "$@" --ram-dump "$f:$movie/ram-$f.bin"; done
  IO_GUARD_QUIET=1 FFTA2_VBLANK_BASE=20 build/native/ffta2-native --rom "$rom" --script "$movie/script" --by-counter \
    --card-gates "$replay/quest.cardgates" --frames 52201 --save "$movie/game.sav" --screens ds "$@" > "$movie/log" 2>&1
fi
# the camoa fixture (tools/native/onescreen/fixtures.tsv "camoa")
camoa=build/native/onescreen/reader-dumps/camoa
if [ ! -f "$camoa/ram-9250.bin" ]; then
  mkdir -p "$camoa"
  cp build/native/onescreen/fixtures/redesign/bazaar/receipt.sav "$camoa/game.sav"
  set --
  for f in 4750 5012 5450 5650 7310 7800 8250 8450 9150 9250; do set -- "$@" --ram-dump "$f:$camoa/ram-$f.bin"; done
  build/native/ffta2-native --rom "$rom" --save "$camoa/game.sav" --script build/native/onescreen/fixtures/clan/camoa.script \
    --frames 9260 --screens ds "$@" > "$camoa/log" 2>&1
fi
# the dispatch and clan-report fixtures (fixtures.tsv "dispatch", "clan-report")
fix=build/native/onescreen/fixtures
disp=build/native/onescreen/reader-dumps/dispatch
if [ ! -f "$disp/ram-8600.bin" ]; then
  mkdir -p "$disp"
  cp "$fix/redesign/bazaar/receipt.sav" "$disp/game.sav"
  set --
  for f in 7500 8100 8600; do set -- "$@" --ram-dump "$f:$disp/ram-$f.bin"; done
  build/native/ffta2-native --rom "$rom" --save "$disp/game.sav" --script "$fix/clan/dispatch.script" \
    --frames 8610 --screens ds "$@" > "$disp/log" 2>&1
fi
report=build/native/onescreen/reader-dumps/clan-report
if [ ! -f "$report/ram-5720.bin" ]; then
  mkdir -p "$report"
  cp "$fix/redesign/stock-map-quests/clan-menu.sav" "$report/game.sav"
  set --
  for f in 5205 5250 5550 5720; do set -- "$@" --ram-dump "$f:$report/ram-$f.bin"; done
  build/native/ffta2-native --rom "$rom" --save "$report/game.sav" --script "$fix/clan/report.script" \
    --frames 5730 --screens ds "$@" > "$report/log" 2>&1
fi
"$out/travel_reader_test" "$dumps" "$rom" "$pub" "$movie" "$camoa" "$disp" "$report"

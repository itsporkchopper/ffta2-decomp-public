#!/bin/sh
# Check the party reader and view (port/ui/read_party.c, view_party.c)
# against RAM dumps of the stock party fixtures, under AddressSanitizer and
# UBSan. The dumps (game RAM: never committed) are made once with the native
# binary into build/native/onescreen/fixtures/party/ram; the view checks need
# the ROM. PNG_DIR (optional) receives each dump's canvas.
#   sh port/tests/party_test.sh [PNG_DIR]
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
rom=${FFTA2_ROM:-baserom.nds}
out=build/native/test
fix=build/native/onescreen/fixtures/redesign/stock-party
ram=build/native/onescreen/fixtures/party/ram
mkdir -p "$out" "$ram"
dump() { # NAME SCRIPT LAST FRAME...
  name=$1 script=$2 last=$3
  shift 3
  missing=0
  for f in "$@"; do [ -f "$ram/$name-$f.bin" ] || missing=1; done
  [ $missing = 1 ] || return 0
  src=$fix; [ -f "$src/$script.script" ] || src=$party
  cp "$src/$script.sav" "$ram/$name.sav"
  set -- $(for f in "$@"; do echo "--ram-dump $f:$ram/$name-$f.bin"; done)
  build/native/ffta2-native --rom "$rom" --save "$ram/$name.sav" --script "$src/$script.script" \
    --frames "$last" --screens ds "$@" > "$ram/$name.log" 2>&1
}
# Set Abilities: the equipment script to the unit menu, Down, A, five A
# for the tutorial pages, Down (tools/native/onescreen/fixtures.tsv)
party=build/native/onescreen/fixtures/party
if [ -f "$fix/equipment.script" ] && [ ! -f "$party/abilities.script" ]; then
  { awk '$1 <= 5008' "$fix/equipment.script"
    printf '5480 keys 128\n5488 keys 0\n5660 keys 1\n5668 keys 0\n'
    for f in 6000 6300 6600 6900 7200; do printf '%d keys 1\n%d keys 0\n' $f $((f + 8)); done
    printf '7600 keys 128\n7608 keys 0\n'; } > "$party/abilities.script"
  cp "$fix/equipment.sav" "$party/abilities.sav"
fi
# One input past a designed state: Down on the roster, A on a disallowed
# candidate, Dismiss Unit, Y in the job list.
variant() { # NAME BASE CUT LINES
  [ -f "$fix/$2.script" ] && [ ! -f "$party/$1.script" ] || return 0
  { awk -v c="$3" '$1 <= c' "$fix/$2.script"; printf "$4"; } > "$party/$1.script"
  cp "$fix/$2.sav" "$party/$1.sav"
}
variant rdown equipment 3618 '4000 keys 128\n4008 keys 0\n'
variant dimmed equipment 99999 '7200 keys 1\n7208 keys 0\n'
variant dismiss equipment 5008 '5480 keys 128\n5488 keys 0\n5550 keys 128\n5558 keys 0\n5620 keys 128\n5628 keys 0\n5690 keys 128\n5698 keys 0\n5800 keys 1\n5808 keys 0\n'
variant jhelp jobs 5668 '6100 keys 2048\n6108 keys 0\n'
if [ -x build/native/ffta2-native ] && [ -f "$rom" ]; then
  dump eq equipment 7110 4000 4600 5200 5800 6500 7100 &
  dump jobs jobs 6510 6000 6500 &
  dump perm permissions 8010 7300 8000 &
  dump ab abilities 7910 6500 7400 7900 &
  dump rdown rdown 4210 4200 &
  dump dimmed dimmed 7410 7400 &
  dump dismiss dismiss 6110 6100 &
  dump jhelp jhelp 6310 6300 &
  wait
fi
clang -target arm64-apple-macos -std=c11 -O1 -g -Wall -Wextra -Wno-unused-parameter -fsanitize=address,undefined \
  -fno-sanitize-recover=undefined -Iport/ui -Iport/runtime \
  -o "$out/party_test" port/tests/party_test.c port/ui/read_party.c port/ui/view_party.c port/ui/textwin.c \
  port/ui/read_item_info.c port/ui/item_info.c \
  port/ui/widgets.c port/ui/motion.c port/ui/glyphs.c port/ui/art.c port/ui/dsl.c port/ui/font.c port/ui/text.c port/ui/romfs.c port/ui/canvas.c \
  port/ui/input.c port/ui/present_fit.c port/ui/strings.c -lz
if [ -n "$1" ]; then mkdir -p "$1"; fi
"$out/party_test" "$ram" "$rom" $1

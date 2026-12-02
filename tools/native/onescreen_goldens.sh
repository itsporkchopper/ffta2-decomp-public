#!/bin/sh
# One-screen view checks on the fixtures in tools/native/onescreen/fixtures.tsv:
#  - --screens ds and --screens wide give identical main RAM + I/O, DS
#    screenshots and saves at every check frame (the views only read);
#  - the expected view (or the fallback) is up at each check frame;
#  - view captures (640x360 canvas and 1280x720 picture) equal the goldens
#    in build/native/onescreen/goldens (game pixels: never committed);
#    --update rewrites them;
#  - pointer replays (tools/native/onescreen/*-pointer.lines) reach the
#    states their "expect:" dumps name.
#   sh tools/native/onescreen_goldens.sh [--update]
# A fixture's save "-" starts from no save (a movie from boot). Its options
# column (optional, comma separated): "counter" runs the script on the
# game's frame counter as tools/native/onescreen_check.sh runs the movies
# (--by-counter, FFTA2_VBLANK_BASE=20), "gates=PATH" adds --card-gates PATH
# (under the fixtures; "gates=replay:FILE" takes FILE from REPLAY_DIR, by
# default the main checkout's build/native, as onescreen_check.sh does).
# Check frames are always physical frames; with "counter" the script's and
# pointer lines' frames are game counts. A pointer file names its fixture
# with a "# fixture: NAME" line (else NAME-details or NAME from its own
# name), and a "# frames: N" line the physical frames it runs; pointer
# replays run in parallel.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
bin=build/native/ffta2-native
fix=build/native/onescreen/fixtures
# The fixtures are gitignored (game state); their hashes are committed
# (docs/native/onescreen-fixtures.md says where each comes from).
missing=0
grep -v '^#' tools/native/onescreen/fixtures.sha256 | while IFS="$(printf '\t')" read -r path want; do
  if [ ! -f "$fix/$path" ]; then
    echo "missing fixture $fix/$path (docs/native/onescreen-fixtures.md)" >&2; echo 1 > "$fix/.missing"
  elif [ "$(shasum -a 256 "$fix/$path" | cut -d' ' -f1)" != "$want" ]; then
    echo "fixture $fix/$path does not match its hash (docs/native/onescreen-fixtures.md)" >&2; echo 1 > "$fix/.missing"
  fi
done
if [ -f "$fix/.missing" ]; then rm -f "$fix/.missing"; exit 2; fi
gold=build/native/onescreen/goldens
out=build/native/onescreen/goldens-run
replay=${REPLAY_DIR:-$(cd "$(git rev-parse --git-common-dir)/.." && pwd)/build/native}
update=0
[ "$1" = --update ] && update=1
rm -rf "${out:?}"
mkdir -p "$out" "$gold"

# run_fixture DIR SAVE SCRIPT FRAMES OPTS ARGS...: one run of the binary,
# output in DIR/log, exit status in DIR/status
run_fixture() {
  d=$1 save=$2 script=$3 frames=$4 opts=$5
  shift 5
  rm -f "$d/game.sav"
  [ "$save" = - ] || cp "$fix/$save" "$d/game.sav"
  set -- --rom baserom.nds --save "$d/game.sav" --script "$script" --frames "$frames" "$@"
  counter=0
  for o in $(echo "$opts" | tr ',' ' '); do
    case "$o" in
      counter) set -- "$@" --by-counter; counter=1 ;;
      gates=replay:*) set -- "$@" --card-gates "$replay/${o#gates=replay:}" ;;
      gates=*) set -- "$@" --card-gates "$fix/${o#gates=}" ;;
    esac
  done
  if [ $counter = 1 ]; then
    IO_GUARD_QUIET=1 FFTA2_VBLANK_BASE=20 "$bin" "$@" > "$d/log" 2>&1 && echo 0 > "$d/status" || echo $? > "$d/status"
  else
    "$bin" "$@" > "$d/log" 2>&1 && echo 0 > "$d/status" || echo $? > "$d/status"
  fi
}

grep -v '^#' tools/native/onescreen/fixtures.tsv | while IFS="$(printf '\t')" read -r name save script last frames views opts; do
  [ -n "$name" ] || continue
  for mode in ds wide; do
    d="$out/$name-$mode"
    mkdir -p "$d"
    set -- --screens "$mode"
    for f in $(echo "$frames" | tr ',' ' '); do
      set -- "$@" --shot "$f:$d/ds-$f.png" --ram-dump "$f:$d/ram-$f.bin"
      [ "$mode" = wide ] && set -- "$@" --view-shot "$f:$d/view-$f.png"
    done
    run_fixture "$d" "$save" "$fix/$script" "$last" "$opts" "$@" &
  done
  wait
  for mode in ds wide; do
    d="$out/$name-$mode"
    [ "$(cat "$d/status")" = 0 ] || { echo "FAIL $name $mode exited $(cat "$d/status")"; tail -3 "$d/log"; echo 1 > "$out/bad"; }
  done
  a="$out/$name-ds" b="$out/$name-wide"
  fail=0
  i=0
  for f in $(echo "$frames" | tr ',' ' '); do
    i=$((i + 1))
    want=$(echo "$views" | cut -d, -f$i)
    # main RAM and I/O must match, except the sound channel registers
    # (0x04000400-0x0400051f): with the widened battlefield (battle_wide, on
    # in battles with or without a view) SOUND8TMR/PNT were seen to differ
    # from --screens ds while main RAM matched, and a --screens ds run with
    # --wide-shot had the wide run's values (docs/native/views/battle.md
    # section 8). Such differences are noted, not failed. So is the +6
    # halfword of gSubOamBuffer's entries (0x02131d04, 128 x 8 bytes):
    # MenuGraphics_DrawSubSpriteGroup builds each entry in a local whose +6
    # it never sets (src/main/MenuGraphics_DrawSubSpriteGroup.c), so the
    # value is whatever its stack held, on the DS too (quest movie, physical
    # frame 59700: entries 12-15).
    if ! cmp -s "$a/ram-$f.bin" "$b/ram-$f.bin"; then
      spu=$(cmp -l "$a/ram-$f.bin" "$b/ram-$f.bin" | awk -v lo=$((0x400000 + 0x400 + 1)) -v hi=$((0x400000 + 0x520)) \
        -v oam=$((0x131d04 + 1)) '
        $1 >= lo && $1 <= hi {next}
        $1 >= oam && $1 < oam + 1024 && ($1 - oam) % 8 >= 6 {unset++; next}
        {other++} END {print (other + 0) " " (unset + 0)}')
      if [ "${spu%% *}" != 0 ]; then
        echo "FAIL $name $f: RAM differs between ds and wide"; fail=1; echo 1 > "$out/bad"; touch "$out/bad-$name"
      elif [ "${spu##* }" != 0 ]; then
        echo "     $name $f: sub-OAM entries' unset +6 halfword differs (never set by the game)"
      else
        echo "     $name $f: sound channel registers differ (seen with the widened battlefield)"
      fi
    fi
    cmp -s "$a/ds-$f.png" "$b/ds-$f.png" || { echo "FAIL $name $f: DS screens differ"; fail=1; echo 1 > "$out/bad"; touch "$out/bad-$name"; }
    # the pass-through view (view_scene.c) is the fallback too
    if grep -Eq "view shot $b/view-$f.png: (no view|pass-through)" "$b/log"; then have=-; else have=view; fi
    if [ "$want" = - ] && [ "$have" != - ]; then echo "FAIL $name $f: a view claimed a state it does not draw"; fail=1; echo 1 > "$out/bad"; fi
    if [ "$want" != - ] && [ "$have" = - ]; then echo "FAIL $name $f: no view (expected $want)"; fail=1; echo 1 > "$out/bad"; fi
    if [ "$want" != - ]; then
      g="$gold/$name-$f.png"
      if [ $update = 1 ] || [ ! -f "$g" ]; then cp "$b/view-$f.png" "$g"; echo "     $name $f: golden written"
      elif ! cmp -s "$b/view-$f.png" "$g"; then echo "FAIL $name $f: view differs from its golden"; fail=1; echo 1 > "$out/bad"; fi
    fi
  done
  cmp -s "$a/game.sav" "$b/game.sav" || { echo "FAIL $name: saves differ"; fail=1; echo 1 > "$out/bad"; touch "$out/bad-$name"; }
  [ $fail = 1 ] || echo "ok   $name: $(echo "$frames" | tr ',' ' ' | wc -w | tr -d ' ') frames checked"
done
for lines in tools/native/onescreen/*-pointer.lines; do
  name=$(basename "$lines" -pointer.lines)
  # the fixture: a "# fixture: NAME" line, else NAME-details or NAME
  fixture=$(sed -n 's/^# fixture: *//p' "$lines" | head -1)
  [ -n "$fixture" ] || fixture=$name
  row=$(grep "^$fixture-details	" tools/native/onescreen/fixtures.tsv || grep "^$fixture	" tools/native/onescreen/fixtures.tsv)
  save=$(echo "$row" | cut -f2) script=$(echo "$row" | cut -f3) opts=$(echo "$row" | cut -f7)
  start=$(grep -v '^#' "$lines" | head -1 | cut -d' ' -f1)
  end=$(grep -v '^#' "$lines" | tail -1 | cut -d' ' -f1)
  d="$out/$name-pointer"
  mkdir -p "$d"
  { awk -v s="$start" '$1 < s' "$fix/$script"; grep -v '^#' "$lines" | sed 's/ expect:[0-9a-f]*$/ check/'; } > "$d/script"
  # name each dump by its line so expectations can be matched
  # (dumpref and plain dump lines both carry expectations)
  grep -v '^#' "$lines" | awk '$2 == "dumpref" || $2 == "dump" {n++; sub(/ expect:/, " "); print n, $NF}' > "$d/expect"
  awk -v s="$start" 'BEGIN{n=0} $1 >= s && ($2 == "dumpref" || $2 == "dump") {n++; $NF = "p" n} {print}' "$d/script" > "$d/script2"
  # game counts run behind physical frames: leave room for the last lines
  frames=$((end + 5))
  case ",$opts," in *,counter,*) frames=$((end + 5000)) ;; esac
  # a "# frames: N" line sets the run's physical frames (a counter fixture
  # whose count runs further behind)
  nf=$(sed -n 's/^# frames: *//p' "$lines" | head -1)
  [ -n "$nf" ] && frames=$nf
  run_fixture "$d" "$save" "$d/script2" "$frames" "$opts" --screens wide &
done
wait
for lines in tools/native/onescreen/*-pointer.lines; do
  name=$(basename "$lines" -pointer.lines)
  d="$out/$name-pointer"
  while read -r n want; do
    have=$(grep " p$n\$" "$d/log" | cut -d' ' -f4)
    [ "$have" = "$want" ] || { echo "FAIL pointer $name step $n: want $want have $have" | tee -a "$d/report"; echo 1 > "$out/bad"; }
  done < "$d/expect"
  grep -q "FAIL pointer $name" "$d/report" 2>/dev/null || echo "ok   pointer $name: $(wc -l < "$d/expect" | tr -d ' ') states reached"
done
[ ! -f "$out/bad" ]

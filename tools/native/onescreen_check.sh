#!/bin/sh
# Check that the one-screen UI (--screens wide) leaves the game unchanged:
# the smoke and quest replays run in --screens ds and --screens wide must
# give the same RAM dumps, DS screenshots and cartridge save. Prints the
# view and fallback frame counts of the wide runs.
#   sh tools/native/onescreen_check.sh [--binary PATH]
# The counter scripts and card gates come from REPLAY_DIR (default: the main
# checkout's build/native; see docs/native/handoff.md Phase 2 and 3).
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
bin=build/native/ffta2-native
[ "$1" = --binary ] && bin=$2
replay=${REPLAY_DIR:-$(cd "$(git rev-parse --git-common-dir)/.." && pwd)/build/native}
out=build/native/onescreen/check
rm -rf "$out"
for movie in smoke quest; do
  for f in "$replay/$movie.counter.script" "$replay/$movie.cardgates"; do
    [ -f "$f" ] || { echo "missing $f" >&2; exit 1; }
  done
done
frames_smoke=50000
frames_quest=80000
# whole main RAM is compared at these frames too (the named peeks alone
# missed a play-time clock difference once)
ram_smoke="12000 20000 30000 39000 45000 50000"
ram_quest="42000 46000 50000 60000 70000 80000"
for movie in smoke quest; do
  eval frames=\$frames_$movie
  eval rams=\$ram_$movie
  for mode in ds wide; do
    d="$out/$movie-$mode"
    mkdir -p "$d/shots"
    dumps=""
    for f in $rams; do dumps="$dumps --ram-dump $f:$d/ram-$f.bin"; done
    sed -E "s#^([0-9]+) shot .*/([^/]+)\$#\\1 shot $root/$d/shots/\\2#" "$replay/$movie.counter.script" > "$d/script"
    (IO_GUARD_QUIET=1 FFTA2_VBLANK_BASE=20 "$bin" --rom baserom.nds --script "$d/script" --by-counter \
      --card-gates "$replay/$movie.cardgates" --frames "$frames" --save "$d/ffta2.sav" \
      --screens "$mode" --layout-check $dumps > "$d/stdout" 2> "$d/stderr"; echo $? > "$d/status") &
  done
done
wait
bad=0
for movie in smoke quest; do
  a="$out/$movie-ds" b="$out/$movie-wide"
  for d in "$a" "$b"; do
    if [ "$(cat "$d/status")" != 0 ]; then
      echo "FAIL $d exited $(cat "$d/status")"; tail -5 "$d/stderr"; bad=1
    fi
  done
  grep '^dump ' "$a/stdout" > "$a/dumps"
  grep '^dump ' "$b/stdout" > "$b/dumps"
  peeks=$(wc -l < "$a/dumps" | tr -d ' ')
  if cmp -s "$a/dumps" "$b/dumps" && [ "$peeks" -gt 0 ]; then echo "ok   $movie: $peeks RAM peeks identical"
  else echo "FAIL $movie: RAM peeks differ ($peeks in ds)"; diff "$a/dumps" "$b/dumps" | head -5; bad=1; fi
  shots=0
  for s in "$a"/shots/*.png; do
    [ -f "$s" ] || continue
    shots=$((shots + 1))
    cmp -s "$s" "$b/shots/$(basename "$s")" || { echo "FAIL $movie: shot $(basename "$s") differs"; bad=1; }
  done
  echo "     $movie: $shots DS shots compared"
  eval rams=\$ram_$movie
  ramdiff=0
  for f in $rams; do
    n=$(cmp -l "$a/ram-$f.bin" "$b/ram-$f.bin" 2>/dev/null | awk '$1 <= 4194304' | wc -l | tr -d ' ')
    [ -f "$a/ram-$f.bin" ] && [ -f "$b/ram-$f.bin" ] || n=missing
    if [ "$n" != 0 ]; then echo "FAIL $movie: main RAM differs at frame $f ($n bytes)"; bad=1; ramdiff=1; fi
  done
  [ $ramdiff = 0 ] && echo "ok   $movie: main RAM identical at frames $rams"
  if cmp -s "$a/ffta2.sav" "$b/ffta2.sav"; then echo "ok   $movie: save identical"
  else echo "FAIL $movie: save differs"; bad=1; fi
  grep '^ui: frames' "$b/stderr" | sed "s/^/     $movie /"
  parity=$(grep '^ui: scene parity' "$b/stderr")
  echo "     $movie $parity"
  case "$parity" in *", 0 mismatches") ;; *) echo "FAIL $movie: the wide classifier disagrees with the stock one"; bad=1 ;; esac
done
exit $bad

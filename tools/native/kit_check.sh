#!/bin/sh
# Run everything that checks the UI kit (port/kit): each
# port/tests/kit_*_test.sh, then build the kit's tools and render every
# example scene at two ticks. Prints one line per step; exits nonzero when
# any step fails. Needs the ROM (FFTA2_ROM or baserom.nds) for most of it.
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root" || exit 1
rom=${FFTA2_ROM:-baserom.nds}
log=build/native/kit/check.log
mkdir -p build/native/kit
failed=0
for test in port/tests/kit_*_test.sh; do
  name=$(basename "$test" .sh)
  if sh "$test" > "$log" 2>&1; then
    echo "ok   $name: $(tail -1 "$log")"
  else
    echo "FAIL $name: $(tail -1 "$log") (log: $log.$name)"
    cp "$log" "$log.$name"
    failed=1
  fi
done
if sh tools/native/kit_build.sh > "$log" 2>&1; then
  echo "ok   kit_build"
else
  echo "FAIL kit_build: $(tail -1 "$log")"
  exit 1
fi
if [ ! -f "$rom" ]; then
  echo "skipped the examples: no ROM"
  exit $failed
fi
for scene in port/kit/examples/*.kit; do
  name=$(basename "$scene" .kit)
  for tick in 0 75; do
    if build/native/kit/kit_compose "$rom" "$scene" "build/native/kit/example-$name-$tick.png" "$tick" > "$log" 2>&1; then
      :
    else
      echo "FAIL example $name at tick $tick: $(tail -1 "$log")"
      failed=1
    fi
  done
done
[ $failed -eq 0 ] && echo "ok   examples"
# the live preview's menu, without a window: scripted keys against the game's list rules
# (two downs and a confirm; three ups wrap to the last item, which is disabled, so that confirm is refused;
# cancel closes the window)
want="menu_selected=4 menu_first=0 menu_confirmed=2 menu_refused=1 menu_open=0"
got=$(SDL_VIDEODRIVER=dummy build/native/kit/kit_preview "$rom" port/kit/examples/command.kit menu_items=5 menu_disabled=0x10 \
  --press "-,-,-,-,down,down,a,up,up,up,a,b,-" --frames 104 2> "$log")
if [ "$got" = "$want" ]; then
  echo "ok   preview menu"
else
  echo "FAIL preview menu: got '$got', want '$want'"
  failed=1
fi
exit $failed

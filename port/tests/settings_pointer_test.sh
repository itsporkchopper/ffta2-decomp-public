#!/bin/sh
# Pointer replay of the settings screen over the Shop view (--screens wide,
# headless): FFTA2_UI_SETTINGS opens it at frame 4390 of the shop-details
# fixture (row 3 of the buy list selected). Clicks on the Party tab and on
# its second row must save that option (logged headless) and leave the
# Shop's cursor alone although the same points select Shop rows; Back
# closes it, and the same click then reaches the Shop. Writes present
# shots to build/native/onescreen/settings-present-*.png.
#   sh port/tests/settings_pointer_test.sh
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
fix=build/native/onescreen/fixtures/redesign/shop
d=build/native/test/settings-pointer
shots=build/native/onescreen
if [ ! -f baserom.nds ] || [ ! -f "$fix/details.sav" ]; then
  echo "skipped: no ROM or shop-details fixture (docs/native/onescreen-fixtures.md)"
  exit 0
fi
mkdir -p "$d" "$shots"
cp "$fix/details.sav" "$d/game.sav"
{
  awk '$1 < 4390' "$fix/details.script"
  cat <<'EOF'
4400 dumpref 02132418 a08 2 before
4410 pointer 100 80
4412 pointer -
4420 pointer 300 76
4422 pointer -
4440 dumpref 02132418 a08 2 during
4450 pointer 630 352
4452 pointer -
4470 pointer 100 80
4472 pointer -
4500 dumpref 02132418 a08 2 after
EOF
} > "$d/script"
FFTA2_UI_SETTINGS=4390 build/native/ffta2-native --rom baserom.nds --save "$d/game.sav" --script "$d/script" \
  --frames 4510 --screens wide --present-shot "4430:$shots/settings-present-shop.png" > "$d/out" 2> "$d/log"
fail=0
want() { grep -q " $1\$" "$d/out" && [ "$(grep " $1\$" "$d/out" | cut -d' ' -f4)" = "$2" ] ||
  { echo "FAIL $1: want $2, have $(grep " $1\$" "$d/out" | cut -d' ' -f4)"; fail=1; }; }
want before 0703
want during 0703
want after 0700
saves=$(grep -c '^settings: save ' "$d/log" || true)
grep -q '^settings: save continue-ap-training on$' "$d/log" && [ "$saves" = 1 ] ||
  { echo "FAIL: expected one save of continue-ap-training, log has $saves"; fail=1; }
# the glyph sets on the Shop view, as a gamepad would show them
for pad in xbox playstation; do
  cp "$fix/details.sav" "$d/game-$pad.sav"
  FFTA2_UI_DEVICE=$pad build/native/ffta2-native --rom baserom.nds --save "$d/game-$pad.sav" \
    --script "$fix/details.script" --frames 4390 --screens wide \
    --present-shot "4380:$shots/settings-present-shop-$pad.png" > /dev/null 2>&1 || { echo "FAIL: $pad capture"; fail=1; }
done
[ $fail = 0 ] && echo "settings_pointer_test: ok"
exit $fail

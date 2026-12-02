#!/bin/sh
# Phase 1 exit test (docs/native/roadmap.md): link every rewritten game
# object with the window and run port/tests/phase1_test.c.
#   sh tools/native/phase1_test.sh      (after tools/native/prepare.py --objects)
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
game_objects=build/native/obj/objects.txt
if [ ! -s "$game_objects" ]; then
  echo "Missing native game object list. Run tools/native/prepare.py --objects." >&2
  exit 1
fi
out=build/native/test
mkdir -p "$out"
CFLAGS="-target arm64-apple-macos -std=gnu11 -O1 -g -DKHDAYS_TEST_WITHOUT_HAL -Iport/compat -Iport/runtime -Ibuild/native/gen -w"
for f in port/runtime/window.c port/runtime/functions.c port/runtime/diag.c port/runtime/io_math.c \
         port/tests/phase1_test.c build/native/gen/ds_functions.c; do
  clang $CFLAGS -c "$f" -o "$out/$(basename "$f" .c).o"
done
cat "$game_objects" > "$out/objects.txt"
ls "$out"/*.o >> "$out/objects.txt"
# the assembly routines and the rest of the runtime come in Phase 2: their
# symbols resolve to nothing until called
clang -target arm64-apple-macos -o "$out/phase1_test" -Wl,-filelist,"$out/objects.txt" \
  -Wl,-undefined,dynamic_lookup -Wl,-w
"$out/phase1_test" extract/usa

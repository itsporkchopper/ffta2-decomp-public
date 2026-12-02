#!/bin/sh
# One boot iteration: rewrite and compile what changed, link, boot N frames.
#   sh tools/native/iterate.sh [FRAMES]
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
log=build/native/prepare.log
mkdir -p build/native
if ! extern/native-venv/bin/python tools/native/prepare.py -j 3 --objects > "$log" 2>&1; then
  tail -12 "$log"
  echo "prepare failed (full output: $log)"
  exit 1
fi
tail -3 "$log"
sh tools/native/build_runtime.sh
log=build/native/boot.log
status=0
build/native/ffta2-native --rom baserom.nds --frames "${1:-120}" > "$log" 2>&1 || status=$?
tail -30 "$log"
exit "$status"

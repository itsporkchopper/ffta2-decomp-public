#!/bin/sh
# Continuous-integration checks, the same locally and in
# .github/workflows/ci.yml: bootstrap and build (tools/setup.sh, which fails
# unless the ROM's SHA-1 matches), the tools selftest, then the headless
# player and the golden smoke movies (tools/smoke.py) on the rebuilt ROM.
#
#   sh tools/ci.sh [--no-build] [--no-smoke]
#
# --no-build skips setup/build (use an existing build/ffta2_usa.nds).
# The player needs melonDS at MELONDS_REV in extern/melonDS (cloned when
# missing), cmake, ninja, zlib and a C++20 compiler.
set -e
cd "$(dirname "$0")/.."
MELONDS_REV=b86390e4428bf38ce4c1ce0e9ca446d6d25955e8
build=1
smoke=1
for a in "$@"; do
  case "$a" in
    --no-build) build=0 ;;
    --no-smoke) smoke=0 ;;
    *) echo "usage: sh tools/ci.sh [--no-build] [--no-smoke]" >&2; exit 2 ;;
  esac
done
if [ "$build" = 1 ]; then
  sh tools/setup.sh
fi
sh tools/selftest.sh
[ "$smoke" = 1 ] || exit 0
if [ ! -d extern/melonDS ]; then
  git clone -q https://github.com/melonDS-emu/melonDS.git extern/melonDS
fi
if [ "$(git -C extern/melonDS rev-parse HEAD)" != "$MELONDS_REV" ]; then
  git -C extern/melonDS fetch -q origin
  git -C extern/melonDS checkout -q "$MELONDS_REV"
fi
if [ ! -x build/headless/ffta2-play ]; then
  cmake -S tools/headless -B build/headless -G Ninja -DCMAKE_BUILD_TYPE=Release >/dev/null
fi
ninja -C build/headless ffta2-play >/dev/null
python3 tools/smoke.py run --rom build/ffta2_usa.nds

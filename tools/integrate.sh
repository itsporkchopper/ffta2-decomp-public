#!/bin/sh
# Integrator step: apply symbol renames to sources, rebuild, verify SHA-1.
# Exits non-zero unless the build printed the OK line, so
# `sh tools/integrate.sh && git commit ...` never commits a broken state.
set -e
cd "$(dirname "$0")/.."
# One grep for every old name (one per name took ~50 s at high load), then
# all substitutions in one perl pass over the files that mention any.
pat=$(awk 'NF == 2 {print $1}' tools/renames.txt | paste -sd'|' -)
sub=$(awk 'NF == 2 {printf "s/\\b%s\\b/%s/g;", $1, $2}' tools/renames.txt)
if [ -n "$pat" ]; then
  grep -rlwE "$pat" src config 2>/dev/null | xargs -r perl -pi -e "$sub" || true
fi
python3 tools/configure.py >/dev/null
# Drop outputs of edges the new build.ninja no longer has (a removed source's
# object), so a reused tree cannot link a stale one.
ninja -t cleandead >/dev/null
# ninja's output streams to build/ninja.log while it runs ([N/M] progress
# lines), so a long build can be watched (tools/status.py shows it).
mkdir -p build
ninja >build/ninja.log 2>&1 || true
grep -E "Undefined|Referenced|rror|MISMATCH|OK build" build/ninja.log || true
python3 tools/progress.py | tail -1
grep -q "^OK build/ffta2_usa.nds 7ec7646c527be6af87e3c7ab0ed454f952842001$" build/ninja.log

#!/bin/sh
# Integrator step: apply symbol renames to sources, rebuild, verify SHA-1.
# Exits non-zero unless the build printed the OK line, so
# `sh tools/integrate.sh && git commit ...` never commits a broken state.
set -e
cd "$(dirname "$0")/.."
while read -r old new; do
  grep -rlw "$old" src config 2>/dev/null | xargs -r perl -pi -e "s/\\b$old\\b/$new/g" || true
done < tools/renames.txt
python3 tools/configure.py >/dev/null
# ninja's output streams to build/ninja.log while it runs ([N/M] progress
# lines), so a long build can be watched (tools/status.py shows it).
mkdir -p build
ninja >build/ninja.log 2>&1 || true
grep -E "Undefined|Referenced|rror|MISMATCH|OK build" build/ninja.log || true
python3 tools/progress.py | tail -1
grep -q "^OK build/ffta2_usa.nds 7ec7646c527be6af87e3c7ab0ed454f952842001$" build/ninja.log

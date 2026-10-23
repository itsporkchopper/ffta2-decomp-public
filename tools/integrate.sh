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
out=$(ninja 2>&1 || true)
printf '%s\n' "$out" | grep -E "Undefined|Referenced|rror|MISMATCH|OK build" || true
python3 tools/progress.py | tail -1
printf '%s\n' "$out" | grep -q "^OK build/ffta2_usa.nds 7ec7646c527be6af87e3c7ab0ed454f952842001$"

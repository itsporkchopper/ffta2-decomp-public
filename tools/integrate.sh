#!/bin/sh
# Integrator step: apply symbol renames to sources, rebuild, verify SHA-1.
set -e
cd "$(dirname "$0")/.."
while read -r old new; do
  grep -rlw "$old" src config 2>/dev/null | xargs -r perl -pi -e "s/\\b$old\\b/$new/g" || true
done < tools/renames.txt
python3 tools/configure.py >/dev/null
ninja 2>&1 | grep -E "Undefined|Referenced|rror|MISMATCH|OK build" || true
python3 tools/progress.py | tail -1

#!/bin/sh
# Integrator step: apply symbol renames to sources, rebuild, verify SHA-1.
# Exits non-zero unless the build printed the OK line, so
# `sh tools/integrate.sh && git commit ...` never commits a broken state.
set -e
cd "$(dirname "$0")/.."
if [ -f tools/fastpython.sh ]; then . tools/fastpython.sh; fi
# Scan for old names as fixed strings when ripgrep is available, then
# replay the registry in order over the files that mention any old name.
scratch=$(mktemp -d)
names=$scratch/old_names
rules=$scratch/renames.pl
paths=$scratch/paths
trap 'rm -f "$names" "$rules" "$paths"; rmdir "$scratch"' EXIT
awk -v names="$names" 'NF == 2 {
  print $1 > names
  printf "s/\\b%s\\b/%s/g;\n", $1, $2
}' tools/renames.txt >"$rules"
if [ -s "$rules" ]; then
  status=0
  if command -v rg >/dev/null 2>&1; then
    rg --no-config --hidden --no-ignore --text --no-unicode \
      -F -w -l -0 -f "$names" src include config >"$paths" || status=$?
  else
    LC_ALL=C grep --null -rlwF -f "$names" src include config >"$paths" || status=$?
  fi
  [ "$status" -le 1 ] || exit "$status"
  xargs -0 -r perl -pi "$rules" <"$paths"
fi
rm -f "$names" "$rules" "$paths"
rmdir "$scratch"
trap - EXIT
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

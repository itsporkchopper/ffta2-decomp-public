#!/bin/sh
# Smoke-test the tools under every Python the agents use. Run before
# committing changes to tools/.
#
#   sh tools/selftest.sh [PYTHON...]    default: /usr/bin/python3 and python3
#
# Checks: every tools/*.py parses with that interpreter's grammar, the unit
# tests in tools/tests pass, and match.py (score/check/args/diff/siblings/
# info), search.py, records.py, board.py, ingest.py and progress.py run on a
# matched function. Writes only under build/selftest/.
cd "$(dirname "$0")/.." || exit 1
pys="$*"
[ -n "$pys" ] || pys="/usr/bin/python3 python3"
F=func_020c0628
fail=0
for py in $pys; do
  if ! command -v "$py" >/dev/null 2>&1; then
    echo "skip $py (not found)"
    continue
  fi
  v=$("$py" -c 'import sys; print("%d.%d" % sys.version_info[:2])')
  bad=0
  run() {
    want=$1
    shift
    out=$("$@" 2>&1)
    rc=$?
    if [ "$rc" != "$want" ]; then
      echo "FAIL [$py $v] (exit $rc, want $want) $*"
      echo "$out" | tail -5
      bad=1
    fi
  }
  run 0 "$py" -B -c 'import ast, sys; [ast.parse(open(f).read(), f) for f in sys.argv[1:]]' tools/*.py
  mods=$(for f in tools/tests/test_*.py; do [ -e "$f" ] && basename "$f" .py | sed 's/^/tools.tests./'; done)
  [ -z "$mods" ] || run 0 "$py" -B -m unittest -q $mods
  run 0 sh -c "\"$py\" -B tools/match.py score $F | grep -qx 0"
  run 0 "$py" -B tools/match.py check $F
  run 0 "$py" -B tools/match.py args $F
  run 0 sh -c "\"$py\" -B tools/match.py diff $F | grep -qx match"
  run 0 "$py" -B tools/match.py siblings $F 2
  run 0 "$py" -B tools/match.py info $F
  run 0 "$py" -B tools/search.py $F --modes pragma --time 60 -j 2 --out build/selftest/search
  run 0 "$py" -B tools/records.py open
  run 0 "$py" -B tools/board.py all
  run 2 "$py" -B tools/ingest.py
  run 0 "$py" -B tools/progress.py
  run 2 "$py" -B tools/fix_undefined.py --help
  if [ $bad -eq 0 ]; then echo "ok [$py $v]"; else fail=1; fi
done
exit $fail

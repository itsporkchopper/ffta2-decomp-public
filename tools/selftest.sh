#!/bin/sh
# Smoke-test the tools under every Python the agents use. Run before
# committing changes to tools/.
#
#   sh tools/selftest.sh [PYTHON...]    default: /usr/bin/python3 and python3
#
# Checks: every tools/*.py parses with that interpreter's grammar, the unit
# tests in tools/tests pass, and match.py (score/check/args/diff/siblings/
# info/brief/lines/align), asmsrc.py, xray.py (when clang is installed), search.py, census.py, records.py, board.py, ingest.py, progress.py, sweep.py, spill.py, blockmodel.py, alias.py, renumber.py (--help),
# claim.py, msg.py and status.py run on a matched function. Also checks the size
# budgets of the docs every agent reads whole (tools/docbudget.sh) and that the
# source citations in docs/formats, docs/mechanics and the research docs still
# resolve (tools/citecheck.py; --fix repoints moved ones). Writes only
# under build/selftest/.
cd "$(dirname "$0")/.." || exit 1
if [ -f tools/fastpython.sh ]; then . tools/fastpython.sh; fi
pys="$*"
[ -n "$pys" ] || pys="/usr/bin/python3 python3"
# Find the matched smoke-test function even after a naming pass.
F=$(awk '$2 ~ /^kind:function\(/ && $NF == "addr:0x020c0628" { print $1; exit }' config/usa/arm9/symbols.txt)
if [ -z "$F" ]; then
  echo "missing main function at 0x020c0628" >&2
  exit 1
fi
fail=0
sh tools/docbudget.sh || fail=1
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
  run 0 "$py" -B tools/native/tests/test_regflow.py
  run 0 sh -c "\"$py\" -B tools/match.py score $F | grep -qx 0"
  run 0 "$py" -B tools/match.py check $F
  run 0 "$py" -B tools/asmsrc.py --help
  run 0 "$py" -B tools/asmsrc.py check DC_WaitWriteBufferEmpty
  run 0 "$py" -B tools/match.py args $F
  run 0 sh -c "\"$py\" -B tools/match.py diff $F | grep -qx match"
  run 0 "$py" -B tools/match.py siblings $F 2
  run 0 "$py" -B tools/match.py info $F
  run 0 sh -c "\"$py\" -B tools/match.py brief $F | grep -q 'diff: match'"
  run 0 "$py" -B tools/claim.py list
  run 0 sh -c "\"$py\" -B tools/match.py lines $F | grep -q MATCH"
  run 0 sh -c "\"$py\" -B tools/match.py align $F | grep -q MATCH"
  run 0 sh -c "\"$py\" -B tools/trial.py --list | grep -q fold"
  command -v clang >/dev/null 2>&1 && run 0 sh -c "\"$py\" -B tools/xray.py $F | grep -q 'every traced'"
  run 0 "$py" -B tools/census.py --help
  run 0 "$py" -B tools/match.py regs $F
  run 0 "$py" -B tools/regions.py split $F 1 --out build/selftest/regions
  run 2 "$py" -B tools/claim.py next
  run 0 "$py" -B tools/msg.py log 1
  run 0 "$py" -B tools/msg.py who
  run 2 "$py" -B tools/msg.py read
  run 0 "$py" -B tools/status.py
  run 0 "$py" -B tools/search.py $F --modes pragma --time 60 -j 2 --no-history --out build/selftest/search
  run 0 "$py" -B tools/search.py $F --history
  run 0 "$py" -B tools/searchhist.py yield
  run 0 "$py" -B tools/records.py open
  run 0 "$py" -B tools/board.py all
  run 2 "$py" -B tools/ingest.py
  run 0 "$py" -B tools/progress.py
  run 0 sh -c "\"$py\" -B tools/sweep.py $F --no-pragmas | grep -q 'best score seen: 0'"
  for tool in spill blockmodel alias renumber; do run 0 "$py" -B tools/$tool.py --help; done
  run 0 sh -c "\"$py\" -B tools/rename.py which func_02018940 | grep -q _fadd"
  run 2 "$py" -B tools/fix_undefined.py --help
  run 0 "$py" -B tools/citecheck.py
  if [ $bad -eq 0 ]; then echo "ok [$py $v]"; else fail=1; fi
done
exit $fail

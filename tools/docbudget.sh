#!/bin/sh
# Size budgets of the docs every agent reads whole. Prints one FAIL line per
# doc over budget and exits 1. Over budget: merge recipes, move history to
# docs/history.md; do not raise the number. Run by selftest.sh, and by
# land.sh on the merged tree (a warning there, since branches that each fit
# can exceed the budget together).
#
#   sh tools/docbudget.sh
cd "$(dirname "$0")/.." || exit 1
BUDGETS="docs/matching-guide.md 50000
docs/HANDOFF.md 12000
AGENTS.md 9000"
echo "$BUDGETS" | while read -r f max; do
  n=$(wc -c <"$f" | tr -d " ")
  if [ "$n" -gt "$max" ]; then
    echo "FAIL $f is $n bytes, over its $max budget"
    exit 1
  fi
done

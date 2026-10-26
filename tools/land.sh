#!/bin/sh
# Land agent branches on main through the SHA-1-gated build. Any agent may
# run it from any worktree; only one landing runs at a time (others wait).
#
#   sh tools/land.sh [--push] BRANCH...
#
# Waits for the landing lock, merges each BRANCH onto the current main in a
# scratch worktree (../ffta2-decomp-land-TIMESTAMP, its own build/), runs
# tools/integrate.sh there and commits any renames it applied. Only if the
# build prints the OK SHA-1 line does main move: the main checkout is
# fast-forwarded and, with --push, pushed to origin. If main moved during the
# build or the main checkout has local edits in the landed files, main is
# left alone and the reason is printed. A failed merge or build keeps the
# scratch worktree for inspection. Merged agent branches are left in place.
set -e
here=$(cd "$(dirname "$0")/.." && pwd)
common=$(cd "$here" && cd "$(git rev-parse --git-common-dir)" && pwd)
root=$(dirname "$common")   # the main checkout, wherever this runs from
push=0
if [ "$1" = "--push" ]; then push=1; shift; fi
if [ $# -eq 0 ]; then
  echo "usage: sh tools/land.sh [--push] BRANCH..." >&2
  exit 2
fi
for b in "$@"; do
  git -C "$root" rev-parse --verify -q "$b^{commit}" >/dev/null || { echo "no such branch: $b" >&2; exit 2; }
done

lock=$common/land.lock
while ! mkdir "$lock" 2>/dev/null; do
  holder=$(cat "$lock/pid" 2>/dev/null || true)
  if [ -n "$holder" ] && ! kill -0 "$holder" 2>/dev/null; then
    echo "removing stale landing lock of pid $holder" >&2
    rm -rf "$lock"
    continue
  fi
  echo "another landing is running (pid ${holder:-?}); waiting..." >&2
  sleep 60
done
echo $$ >"$lock/pid"
trap 'rm -rf "$lock"' EXIT INT TERM

ts=$(date +%Y%m%d-%H%M%S)
wt=$(dirname "$root")/ffta2-decomp-land-$ts
echo "$wt" >"$lock/worktree"   # status.py shows this landing's progress, not older scratch trees
base=$(git -C "$root" rev-parse main)
git -C "$root" worktree add -q -b "land/$ts" "$wt" main
for d in extract roms extern baserom.nds; do
  [ -e "$root/$d" ] && ln -s "$root/$d" "$wt/$d"
done
ln -s "$root/tools/bin" "$wt/tools/bin"
for b in "$@"; do
  if ! git -C "$wt" merge -q --no-edit -m "merge $b" "$b"; then
    echo "merge of $b failed; resolve in $wt or merge main into the branch first" >&2
    exit 1
  fi
done
# Union merges of records can duplicate rows or bullets; prune before the build.
if (cd "$wt" && python3 tools/records.py prune >/dev/null) && ! git -C "$wt" diff --quiet -- docs; then
  git -C "$wt" add docs && git -C "$wt" commit -qm "docs: prune duplicate records after merge"
fi
log=$wt.log
if ! (cd "$wt" && (sh tools/integrate.sh || sh tools/integrate.sh)) >"$log" 2>&1; then
  echo "build failed, main unchanged; see $log and $wt" >&2
  grep -E "Undefined|MISMATCH|rror" "$log" | head -20 >&2
  exit 1
fi
awk -F'\t' '$4 ~ /arm9\.o$/ {printf "link %ds\n", ($2 - $1) / 1000}' "$wt/build/.ninja_log" >>"$log" 2>/dev/null || true
grep -E "^OK build|^total|^link " "$log"
git -C "$wt" add -A src config
git -C "$wt" diff --cached --quiet || git -C "$wt" commit -q -m "config: apply symbol renames"
new=$(git -C "$wt" rev-parse HEAD)
git -C "$root" worktree remove --force "$wt"
if [ "$(git -C "$root" rev-parse main)" != "$base" ]; then
  echo "built OK, but main moved during the build (someone committed to it); the combination is unverified." >&2
  echo "Run land.sh again. The result built on the old main is on branch land/$ts (delete it)." >&2
  exit 1
fi
if git -C "$root" merge -q --ff-only "$new"; then
  git -C "$root" branch -q -D "land/$ts"
  echo "main -> $(git -C "$root" rev-parse --short HEAD)"
  if [ $push -eq 1 ]; then git -C "$root" push -q origin main && echo pushed; fi
else
  echo "built OK, but the main checkout could not fast-forward: it has local changes in the landed files." >&2
  echo "The verified result is on branch land/$ts; clean the checkout, then git merge --ff-only land/$ts." >&2
  exit 1
fi

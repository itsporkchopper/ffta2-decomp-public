#!/bin/sh
# Land agent branches on main through the SHA-1-gated build. Any agent may
# run it from any worktree; only one landing runs at a time (others wait).
#
#   sh tools/land.sh [--push] BRANCH...
#
# Waits for the landing lock, merges each BRANCH onto the current main in the
# landing worktree (../ffta2-decomp-landing, its own build/), runs
# tools/integrate.sh there and commits any renames it applied. Only if the
# build prints the OK SHA-1 line and every doc source citation of the merged
# tree still resolves (tools/citecheck.py) does main move: the main checkout is
# fast-forwarded and, with --push, pushed to origin. If main moved during the
# build or the main checkout has local edits in the landed files, main is
# left alone and the reason is printed. Merged agent branches are left in place.
#
# The landing worktree is kept between landings: checking out the new main
# rewrites only the files that changed, so ninja rebuilds only those (a fresh
# tree spent ~3 minutes on 7000 compile-cache hits). A failed merge or build
# leaves it as it was for inspection until the next landing resets it.
# The log of each landing is ../ffta2-decomp-land-TIMESTAMP.log.
set -e
here=$(cd "$(dirname "$0")/.." && pwd)
[ -f "$here/tools/fastpython.sh" ] && . "$here/tools/fastpython.sh"
common=$(cd "$here" && cd "$(git rev-parse --git-common-dir)" && pwd)
root=$(dirname "$common")   # the main checkout, wherever this runs from
# Always land with main's copy of this script: a branch's copy may be older.
if [ "$here" != "$root" ] && [ -f "$root/tools/land.sh" ]; then
  exec sh "$root/tools/land.sh" "$@"
fi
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
wt=$(dirname "$root")/ffta2-decomp-landing
log=$(dirname "$root")/ffta2-decomp-land-$ts.log
echo "$wt" >"$lock/worktree"   # status.py shows this landing's progress
base=$(git -C "$root" rev-parse main)
if [ -d "$wt" ]; then
  git -C "$wt" merge --abort 2>/dev/null || true
  git -C "$wt" reset -q --hard
  git -C "$wt" clean -fdq   # untracked files only; build/ and the links are ignored
  git -C "$wt" checkout -q -B "land/$ts" main
else
  # Like tools/worktree.sh: the tree lives under a .noindex directory (Spotlight
  # skips it) and $wt is a symlink to it.
  real=$(dirname "$root")/ffta2-decomp-worktrees.noindex/landing
  mkdir -p "$(dirname "$real")"
  git -C "$root" worktree add -q -b "land/$ts" "$real" main
  ln -s "$real" "$wt"
  for d in extract roms extern baserom.nds; do
    [ -e "$root/$d" ] && ln -s "$root/$d" "$wt/$d"
  done
  ln -s "$root/tools/bin" "$wt/tools/bin"
fi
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
elf=$wt/build/usa/arm9.o
before=$(stat -f %m "$elf" 2>/dev/null || stat -c %Y "$elf" 2>/dev/null || echo none)
if ! (cd "$wt" && (sh tools/integrate.sh || sh tools/integrate.sh)) >"$log" 2>&1; then
  echo "build failed, main unchanged; see $log and $wt (kept until the next landing)" >&2
  grep -E "Undefined|MISMATCH|rror" "$log" | head -20 >&2
  exit 1
fi
# Link time, when this landing linked (an incremental build may not need to).
if [ "$(stat -f %m "$elf" 2>/dev/null || stat -c %Y "$elf" 2>/dev/null)" != "$before" ]; then
  awk -F'\t' '$4 ~ /arm9\.o$/ {t = ($2 - $1) / 1000} END {if (t != "") printf "link %ds\n", t}' \
    "$wt/.ninja_log" >>"$log" 2>/dev/null || true
fi
grep -E "^OK build|^total|^link " "$log"
# A branch that moved or regrouped a source can leave doc citations pointing
# at files that no longer exist; refuse the combination rather than land them.
if [ -f "$wt/tools/citecheck.py" ] && ! (cd "$wt" && python3 -B tools/citecheck.py) >>"$log" 2>&1; then
  echo "built OK, but doc citations are stale in the merged tree; main unchanged." >&2
  grep -E "stale citations|: no such source|outside" "$log" | tail -10 >&2
  echo "Run python3 tools/citecheck.py --fix on the branch (after merging main), commit, land again." >&2
  exit 1
fi
budget=$( [ -f "$wt/tools/docbudget.sh" ] && sh "$wt/tools/docbudget.sh" ) || true
git -C "$wt" add -A src config
git -C "$wt" diff --cached --quiet || git -C "$wt" commit -q -m "config: apply symbol renames"
new=$(git -C "$wt" rev-parse HEAD)
git -C "$wt" checkout -q --detach   # frees land/$ts so it can be deleted
if [ "$(git -C "$root" rev-parse main)" != "$base" ]; then
  echo "built OK, but main moved during the build (someone committed to it); the combination is unverified." >&2
  echo "Run land.sh again. The result built on the old main is on branch land/$ts (delete it)." >&2
  exit 1
fi
if git -C "$root" merge -q --ff-only "$new"; then
  git -C "$root" branch -q -D "land/$ts"
  echo "main -> $(git -C "$root" rev-parse --short HEAD)"
  if [ $push -eq 1 ]; then git -C "$root" push -q origin main && echo pushed; fi
  [ -z "$budget" ] || echo "WARN docs over budget on main: $budget" >&2
else
  echo "built OK, but the main checkout could not fast-forward: it has local changes in the landed files." >&2
  echo "The verified result is on branch land/$ts; clean the checkout, then git merge --ff-only land/$ts." >&2
  exit 1
fi

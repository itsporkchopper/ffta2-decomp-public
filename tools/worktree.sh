#!/bin/sh
# Create an agent worktree: ../ffta2-decomp-NAME on a new branch agent/NAME
# from main. The tree itself is ../ffta2-decomp-worktrees.noindex/NAME and
# ../ffta2-decomp-NAME a symlink to it: Spotlight skips everything under a
# directory whose name ends in .noindex (checked 2026-10-26: nested files
# and files written through the symlink stay unindexed; a
# .metadata_never_index file in a folder does not stop it), so a new
# worktree's ~7500 files no longer start a burst of mdworker indexing.
# `git worktree remove ../ffta2-decomp-NAME` works through the symlink;
# delete the symlink after it. The gitignored ROM, extracted files, toolchain and build/ cache
# (asm_ref, batches, ghidra pseudocode, board) are shared with the main
# checkout through symlinks. Agents work and commit there; the integrator
# lands the branch with tools/land.sh. Agents never run the full build.
#
#   sh tools/worktree.sh NAME
set -e
root=$(cd "$(dirname "$0")/.." && pwd)
name=$1
if [ -z "$name" ] || [ $# -ne 1 ]; then
  echo "usage: sh tools/worktree.sh NAME" >&2
  exit 2
fi
# The main checkout (this script may run from a worktree, whose real path
# is inside the .noindex directory).
main=$(cd "$root" && cd "$(git rev-parse --git-common-dir)/.." && pwd)
link=$(dirname "$main")/ffta2-decomp-$name
# A link left by an earlier `git worktree remove` of the same name.
[ -L "$link" ] && [ ! -e "$link" ] && rm "$link"
if [ -e "$link" ] || [ -L "$link" ]; then
  echo "$link already exists" >&2
  exit 1
fi
dir=$(dirname "$main")/ffta2-decomp-worktrees.noindex/$name
mkdir -p "$(dirname "$dir")"
git -C "$main" worktree add -b "agent/$name" "$dir" main
ln -s "$dir" "$link"
for d in extract roms extern build baserom.nds; do
  [ -e "$main/$d" ] && ln -s "$main/$d" "$dir/$d"
done
ln -s "$main/tools/bin" "$dir/tools/bin"
echo "$link -> $dir (branch agent/$name)"

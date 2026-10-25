#!/bin/sh
# Create an agent worktree: ../ffta2-decomp-NAME on a new branch agent/NAME
# from main. The gitignored ROM, extracted files, toolchain and build/ cache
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
dir=$(dirname "$root")/ffta2-decomp-$name
git -C "$root" worktree add -b "agent/$name" "$dir" main
for d in extract roms extern build baserom.nds; do
  [ -e "$root/$d" ] && ln -s "$root/$d" "$dir/$d"
done
ln -s "$root/tools/bin" "$dir/tools/bin"
echo "$dir (branch agent/$name)"

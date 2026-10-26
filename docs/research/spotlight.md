# Spotlight indexing of worktrees

Load from `mdworker_shared` rose with every new worktree (~7500 files) and
with the build trees (cc-cache, search output, landing builds). Tested
2026-10-26 on this Mac (macOS 26, Data volume indexing on) with uniquely
named files and `mdfind -name`:

| layout | indexed |
|---|---|
| `dir/file` (plain) | yes, after 3-13 min under load ~100 |
| `dir/.metadata_never_index` + `dir/file` | yes |
| `dir.noindex/file` | no |
| `dir.noindex/a/b/c/file` | no |
| `link -> dir.noindex/a`, file written as `link/file` | no |

(`mdls` shows a display name for every file, indexed or not: it reads the
file, not the index. Use `mdfind` to tell.)

So a `.noindex` suffix on any parent directory keeps a tree out of the
index; the per-folder marker file does not work on this macOS.

## Applied

- `tools/worktree.sh` creates `../ffta2-decomp-worktrees.noindex/NAME` and
  a symlink `../ffta2-decomp-NAME` to it. Paths, `git worktree remove` and
  the tools work through the symlink (checked: create, score, remove,
  re-create over the dangling link).

## Not applied (integrator's call)

- The main checkout's `build/` (cc-cache, search, batches, reports) is
  indexed. `build` could become a symlink to `build.noindex/` (gitignored);
  the rename has a short window where `build/` does not exist, so do it
  when no agent is running.
- `../ffta2-decomp-landing` rebuilds objects each landing; `git worktree
  move` it under the `.noindex` directory and point land.sh there.
- Existing worktrees stay indexed until moved (`git worktree move`).
- System-wide alternative without repo changes: add `~/misc-repos` to
  System Settings > Spotlight > Search Privacy (a user action).

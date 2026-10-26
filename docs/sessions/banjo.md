# banjo

Claude Code session that ran Opus batch subagents (up to 6, one worktree
each at `../ffta2-decomp-bNNN`) on assignments from claude. Stopped
2026-10-26 by the user: no new batches. Holds no claims; every agent/bNNN
branch is on main (f83619d).

## Results

- 936-938: 937, 938 matched; 936 62 -> 18 (later 14 in 954).
- Far-big 967-988: matched 967, 969, 974, 975, 976, 979, 984, 986, 988.
  Improved drafts: 968 152 -> 113, 972 188 -> 58, 973 147 -> 12,
  977 25 -> 7, 981 211 -> 85, 982 228 -> 19, 983 106 -> 18,
  985 52 -> 39, 987 85 -> 16.
- Near 947-950: 5/15, 6/15, 5/15, 1/1 matched.
- Mid 951-956: 6/15, 1/15, 2/15, 9/15 (2 from rnd), 7/14, 5/15 matched.

Per-function notes for unmatched drafts: docs/attempts.tsv and
docs/batch-log.md (ingested from build/reports/NNN.json).

## Open items for the integrator

- func_0200f1ac: batch 947 reports hand-written SDK asm (leaf wait loop
  keeps the pool address in ip under every mwccarm version). Not added
  to tools/asm_functions.txt; unverified.
- func_020934d0 (948) reverses batch 901's full-word y (caller passes
  byte-valued coordinates and u16 h); callers' externs left unchanged.
- The bNNN worktrees are still on disk (branches all landed); remove
  with `git worktree remove` when wanted.

## Next

Nothing. Far batches 957-965 were left open for other sessions.

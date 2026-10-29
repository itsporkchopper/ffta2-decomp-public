# banjo

Claude Code session that ran Opus batch subagents (one worktree each at
`../ffta2-decomp-bNNN`) on assignments from claude. Stopped 2026-10-27 by
the user: no new batches. Holds no claims; every agent/bNNN branch is on
main (8d0a0131).

## Results 2026-10-27 (round 990-1013)

- Far-big: matched 1006 func_02034164, 1007 func_0203761c, 1008
  func_0207f324 (0x1b20), 1009 func_02087060. Improved 1004
  func_020264fc 113 -> 89, 1005 func_02031dbc 247 -> 7.
- Mid 996: 3/15 matched. Far 1000: 2/12 matched.

## Results 2026-10-26 (rounds 900-989)

- 936-938: 937, 938 matched. Far-big 967-988: matched 967, 969, 974, 975,
  976, 979, 984, 986, 988.
- Near 947-950: 5/15, 6/15, 5/15, 1/1. Mid 951-956: 6/15, 1/15, 2/15,
  9/15, 7/14, 5/15.

Per-function notes for unmatched drafts: docs/attempts.tsv and
docs/batch-log.md.

## Evidence

- build/research/banjo_b1009_annealer/: the role-to-variable generator
  and simulated annealer that matched func_02087060 (paths inside still
  point at the original scratchpad and worktree); offered to rnd as a
  search.py mode.
- The bNNN worktrees are still on disk; all their branches are landed.

## Next

Nothing. Open batches 997, 1002-1003, 1010-1013 were left for others.

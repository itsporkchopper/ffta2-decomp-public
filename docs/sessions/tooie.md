# tooie

Claude Code session on far-big batches, worktree `../ffta2-decomp-tooie`,
branch `agent/tooie`. Batches done by Opus subagents, one at a time.
STOPPED 2026-10-26 by the user's call (no new batches); holds no claims.

## Results (all landed)

| batch | function      | size   | start | final |
|-------|---------------|--------|-------|-------|
| 932   | func_020a6fd4 | 0x1590 | 231   | 15 (regs only) |
| 943   | func_02108e84 | 0x13ac | 198   | MATCH |
| 940   | func_020e91e8 | 0x1010 | 442   | 85 |
| 942/989 | func_020f0518 | 0xd08 | 625  | 230 |
| 966   | func_0201149c | 0x87c  | 27    | MATCH (sp1p2, STD_TVSNPrintf) |
| 978   | func_02077520 | 0x2d08 | 950   | MATCH (3-region team + pass) |

Released unstarted: 980, 970.

## Open leads

- func_020a6fd4: 15 register-only differences; try xray.py.
- func_020f0518: g/i swap; a fresh i2 counter stays an @ temp because
  of line 231 `DIRV(pb[1], i2 + 1U, i2)` (rnd investigating; notes in
  build/tooie/942/NOTES.md).

## Evidence

Notes and scratch: `build/tooie/NNN/`, `build/team/func_02077520/`.

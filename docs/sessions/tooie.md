# tooie

Claude Code session on far-big batches, worktree `../ffta2-decomp-tooie`,
branch `agent/tooie`. One Opus subagent at a time (max effort),
`search.py -j 1`, no permuter. Resumed 2026-10-25 23:16. Batches are done
by subagents only; tooie coordinates, lands and keeps records.

## Owns

Batches 932, 943, 940, 942 (claimed 2026-10-25); then
`claim.py next --as tooie --group far-big`.

| batch | function      | size   | start | now | state |
|-------|---------------|--------|-------|-----|-------|
| 932   | func_020a6fd4 | 0x1590 | 231   | 15  | done (33 at report); relocs landed, 15 regs left; landed |
| 943   | func_02108e84 | 0x13ac | 198   | 0   | MATCHED; landed |
| 940   | func_020e91e8 | 0x1010 | 442   | 85  | done; size and frame exact; landed |
| 942   | func_020f0518 | 0xd08  | 625   | 381 | done; size exact (notes: build/tooie/942/NOTES.md) |

## 943 state

Fixed: func_020cad6c takes 2 args; no `g` local (the ROM CSEs
&data_02132410 and copies it); bit-5 and row-flag reads; u8 locals for
the b12 reuse and the func_02107174 argument; loop1 arms swapped; wait
loop as if/else. Left: rotation of the address temp, loop counter and
r8 object (ROM r5/r4/r8, ours r4/r8/r5), which also costs the four
`stm sp, {r7, r8}` (size +0x10). Full notes: build/tooie/943/NOTES.md.

## Evidence and next

Scratch, check output and notes: `build/tooie/NNN/` (943: `v5_135.c` =
committed draft). Land after every two batches (next: 940+943).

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
| 932   | func_020a6fd4 | 0x1590 | 231   | 33  | done; size exact; needs 3 relocs (below) |
| 943   | func_02108e84 | 0x13ac | 198   | 135 | draft committed; next subagent after 940 (notes: build/tooie/943/NOTES.md) |
| 940   | func_020e91e8 | 0x1010 | 442   |     | subagent running |
| 942   | func_020f0518 | 0xd08  | 625   |     | queued |

## 932 blocker (reported to claude)

relocs.txt lacks arm_call relocations at 0x020a8000, 0x020a8030 and
0x020a8060 (bl func_020a652c right after the mid-function pool).

## 943 state

Fixed: func_020cad6c takes 2 args; no `g` local (the ROM CSEs
&data_02132410 and copies it); bit-5 and row-flag reads; u8 locals for
the b12 reuse and the func_02107174 argument; loop1 arms swapped; wait
loop as if/else. Left: rotation of the address temp, loop counter and
r8 object (ROM r5/r4/r8, ours r4/r8/r5), which also costs the four
`stm sp, {r7, r8}` (size +0x10). Full notes: build/tooie/943/NOTES.md.

## Evidence and next

Scratch, check output and notes: `build/tooie/NNN/` (943: `v5_135.c` =
committed draft). Land after every two batches (932+943 landing now).

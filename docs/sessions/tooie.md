# tooie

Claude Code session on far-big batches, worktree `../ffta2-decomp-tooie`,
branch `agent/tooie`. One Opus subagent at a time (max effort),
`search.py -j 1`, no permuter. PAUSED 2026-10-25 22:38 (coordinator):
waiting for a resume message.

## Owns

Batches 932, 943, 940, 942 (claimed 2026-10-25); then
`claim.py next --as tooie --group far-big`.

| batch | function      | size   | start | now | state |
|-------|---------------|--------|-------|-----|-------|
| 932   | func_020a6fd4 | 0x1590 | 231   | 33  | done; size exact; needs 3 relocs (below) |
| 943   | func_02108e84 | 0x13ac | 198   | 135 | tooie by hand; draft committed, no search yet |
| 940   | func_020e91e8 | 0x1010 |       |     | subagent, paused at a checkpoint |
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
`stm sp, {r7, r8}` (size +0x10). Next: search.py -j 1, 1800 s.

## Evidence

- Scratch variants and check output: `build/tooie/NNN/` in the worktree
  (943: `v5_135.c` is the committed draft). 940 notes:
  `build/tooie/940/NOTES.md`.
- Reports: `build/reports/NNN.json`, ingested on this branch.

## Next

Commit each batch as `src: batch NNN`, then `docs: record batch NNN`.
Land with `sh tools/land.sh --push agent/tooie` after every two batches
(932 and 943 are the first pair).

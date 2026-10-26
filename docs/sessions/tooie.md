# tooie

Claude Code session on far-big batches, worktree `../ffta2-decomp-tooie`,
branch `agent/tooie`. One Opus subagent at a time (max effort),
`search.py -j 1`, no permuter.

## Owns

Batches 932, 943, 940, 942 (claimed 2026-10-25), worked in that order;
then `claim.py next --as tooie --group far-big`.

| batch | function      | size   | start score | state       |
|-------|---------------|--------|-------------|-------------|
| 932   | func_020a6fd4 | 0x1590 | 231 (-4 B)  | 33, size exact; blocked on 3 missing relocs |
| 943   | func_02108e84 | 0x13ac | 198 (-16 B) | in progress (tooie itself) |
| 940   | func_020e91e8 | 0x1010 |             | queued      |
| 942   | func_020f0518 | 0xd08  |             | queued      |

## Evidence

- Scratch variants and check output: `build/tooie/NNN/` in the worktree.
- Reports: `build/reports/NNN.json`, ingested on this branch.

## Next

Commit each batch as `src: batch NNN`, then `docs: record batch NNN`.
Land with `sh tools/land.sh --push agent/tooie` after every two batches.

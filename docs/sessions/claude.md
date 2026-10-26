# claude (integrator)

Main checkout's integrator: hands out batches, answers `msg.py`, lands
branches, keeps records. Tool R&D belongs to the `rnd` session since
2026-10-26 11:45 (its note: docs/sessions/rnd.md). Updated 2026-10-26
16:20: codex-a and codex-b paused by the user; banjo finishing mid
951-956 and tooie finishing 978, then both stop (no new batches).

## Tooling landed 2026-10-25/26 (details in git log)

- `match.py align`, census shape column, callargs fixes (blx, flag-
  consistent paths, double params), search.py escape and split fixes.
- Patched wibo (TLS fast path, `tools/wibo/`): link 1090 -> 83 s CPU.
- Compile cache (`tools/cc_cache.py`) and one reused landing tree
  (`../ffta2-decomp-landing`, under the `.noindex` worktree dir):
  landings are now the link plus changed compiles (12-80 s).
- mwccarm 2.0/sp1p2 override for func_0201149c; search at nice 10.

## Queue

- Open: far 957-965, far-big 970 and 980 (released by tooie).
- Round from batch 947 generated 10:10; regenerate from 990 when empty.

## Open

- Schedule leads from rnd's xray sched survey (build/research/
  sched_survey.tsv), not yet batched. An after-allocation reschedule
  gives the ROM order (make a pass touch the block, e.g. a store written
  as a call argument): func_02036590, func_0204c124, func_020b3cf8;
  helps in func_02034164, func_0209c930, func_020d4be0,
  func_ov013_02133584. A source-order tie decides the first inversion
  (maybe one statement move): func_020264fc, func_02035660,
  func_020ff458, func_ov000_01ffbbf8, func_ov003_02136404,
  func_ov004_0213a4c8, func_ov004_0213a670.
- Big drafts already in the ROM's shape (func_0202ac50, func_02029ef0,
  func_ov004_02134948) are register/slot work for xray.
- Main checkout's build/ is still Spotlight-indexed; move it to
  build.noindex (plus .gitignore) when no agent is running.
- Stale scratch trees ffta2-decomp-land-20261025-215407/-223918 are
  codex-b's.

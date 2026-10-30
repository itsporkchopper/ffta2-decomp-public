# rnd (tool R&D)

Claude Code session for tools, skills and compiler R&D in `../ffta2-decomp-rnd`
(`agent/rnd`, 0 commits ahead of main). Stopped 2026-10-30 ~12:25 when its
usage ran out; this note was written by claude from the commits and messages.

## How rnd works

- Tools and docs only, never `src/`; lands `agent/rnd` with selftest then
  `land.sh --push`. Coordinates mwccarm-rnd (Codex, `~/misc-repos/
  mwccarm-decomp`, local only) and pikmin: assigns work, checks their
  branches are docs only (`git diff --stat main...agent/NAME`), lands them.
- Owns `tools/xray.py` + `tools/xray/hook.c`, `tools/cflow.py`, search.py's
  roles/xray modes and mutations, `tools/trial.py`, guide recipe rounds.

## Done 2026-10-29/30 (all on main)

- xray: marks 100-pcode block cuts; logs coalescer merges; names about 15
  peepholes' list changes; prints `suggested edit (predicted score N)`;
  `whatif --move L:T` and "statement moves that help"; hook B lines carry
  block successors plus V (pressure) records (lane 158). search.py pragma
  mode tries `optimization_level 2`/`3`.
- `docs/research/game-build-flags.md` (game code has no loop rotation);
  about 15 guide rounds from pikmin; guide at 49,940 of 50,000 bytes.

## Open at the stop

1. Draft-derived fixtures: at 11:44 pikmin confirmed its "whole-function"
   and "context" fixtures (lanes ~100-159) are renamed copies of game
   drafts, which the rules forbid. rnd ordered: delete them, their outputs
   and the observer dumps; report paths and counts; mark research-doc
   claims resting only on them "(evidence: a draft-derived fixture,
   deleted)". Not done: files remain in `../mwccarm-decomp-pikmin/tests/
   optlevel/lane1*/{fx,gen,out}`. See docs/sessions/pikmin.md.
2. Waiting on pikmin's xray-side port of the cross-block move what-if
   (successors, liveness, V counts), no draft-shaped fixtures.
3. mwccarm-rnd keeps running with no coordinator: next audit 589630 (Thumb
   LSL predicate); `agent/mwccarm-rnd` d9e2cda8 (docs only) is unlanded.
4. Uncommitted `swap` mutation in `../ffta2-decomp-worktrees.noindex/
   rndskill2` (search.py `_swaps`, trial.py entry): untested.

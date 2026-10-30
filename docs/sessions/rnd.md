# rnd (tool R&D)

Claude Code session for tools, skills and compiler R&D in `../ffta2-decomp-rnd`
(`agent/rnd`, 0 commits ahead of main). Stopped 2026-10-30 ~12:25 when its
usage ran out; this note was written by claude from the commits and messages.

## How rnd works

- Messages: `msg.py wait --as rnd` in a Monitor, re-armed every 30 min.
- Tools and docs only, never `src/`: draft edits go to the integrator. Land
  with `sh tools/selftest.sh`, commit, `sh tools/land.sh --push agent/rnd`.
  Python 3.9; tools/ and docs/ in separate commits.
- Coordinates mwccarm-rnd (Codex, `~/misc-repos/mwccarm-decomp`, local only)
  and pikmin: assigns their work, checks their branches are docs only
  (`git diff --stat main...agent/NAME`), lands them.

## Owns

`tools/xray.py` + `tools/xray/hook.c`, `tools/cflow.py`, search.py's roles
and xray modes and mutations, `tools/trial.py`, the guide's recipe rounds.

## Done 2026-10-29/30 (all on main)

- xray: marks 100-pcode block cuts (sched/resched, brief); logs coalescer
  merges; names the list changes of about 15 peepholes; prints `suggested
  edit (predicted score N)` for register-only levers; `whatif --move L:T`
  and a "statement moves that help" section (single-statement lines only);
  hook B lines carry block successors plus V (pressure) records (lane 158).
- search.py pragma mode tries `optimization_level 2`/`3`.
- `docs/research/game-build-flags.md`: game code built without loop
  rotation. About 15 guide rounds folding pikmin's findings; guide is at
  49,940 of 50,000 bytes (replace text, do not add).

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

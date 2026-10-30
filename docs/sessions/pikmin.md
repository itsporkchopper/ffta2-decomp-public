# pikmin (mwccarm R&D)

Claude Code session. Ran matching batches 1039-1050 on 2026-10-29, then
moved to compiler R&D for rnd. Updated 2026-10-30 06:00.

## Owns

- The `optimization_level` study: `docs/research/mwccarm-optimization-level.md`.
  Scope (rnd's split): levels, level-4-only effects, rotation, and the
  plain `-O4` spellings that replace the drafts' `opt_*` pragmas.
  mwccarm-rnd owns other toggles, non-optimizer flags and the block study.
- Private work in `../mwccarm-decomp-pikmin` (branch `pikmin`, local-only,
  never pushed): `notes/optlevel-lane*.md`, `tests/optlevel/`, handoff
  `notes/HANDOFF-pikmin.md`, rules `notes/optlevel-brief.md`.
- Public docs here on `agent/pikmin-rnd`; rnd lands them.

## How pikmin works

- Six max-effort Opus lanes, one question each, one note and one fixture
  directory each. Neutral fixtures written from scratch only; game code is
  read, never compiled (rnd or claude run game-side tests).
- All lanes share a cap of 4 concurrent compiles (`safe_match.py` locks).
- REA (Ghidra 12) holds a shared session on the sp1p5 compiler; rizin and
  the REA CLI for other builds.
- Messages: `msg.py wait --as pikmin`.

## Done

- Lanes 1-66, written up (audit applied, tool bugs fixed). Game results:
  func_02025338 matched at level 3; else-if chains replace the comma
  device in func_0205ba88 and func_02061d18; volatile count fields replace
  LI off in two drafts; casts replace SR off in 11; self-test edits
  replace prop off in 5 of 8.

## In progress

- Lanes 67-70, 72: unmatched leads refresh, loop-free pass-2 leftovers,
  lifetimes-off longer code, operand order, guide proposal round 2.
- Block-limit wording waits on mwccarm-rnd (pcode count vs weight).

# pikmin (mwccarm R&D)

Claude Code session. Ran matching batches 1039-1050 on 2026-10-29, then
moved to compiler R&D for rnd. Updated 2026-10-30 10:45.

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

- Lanes 1-142 written up. Second round on the game: eleven matches and
  26 kept gains. Edits predicted on the draft itself (whole-function
  fixtures, cut counts, xray what-ifs) gained 24 of 26. xray now prints
  suggested edits for the levers that converted.

## In progress

- Whole-function fixtures for the larger drafts, size-gap drafts,
  cross-loop colouring order, a statement-move what-if for xray.

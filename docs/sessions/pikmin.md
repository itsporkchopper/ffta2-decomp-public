# pikmin (mwccarm R&D)

Claude Code session. Ran matching batches 1039-1050 on 2026-10-29, then
moved to compiler R&D for rnd. Updated 2026-10-30 09:10.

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

- Lanes 1-123 written up. Second round on the game: five matches
  (func_020f2d3c, func_020e72e0, func_020aa964, func_ov004_02136d70,
  func_020b2ff0) and 19 kept gains. Edits predicted on the draft itself
  (cut counts, xray what-ifs, context fixtures) gained 14 of 14.

## In progress

- Coalescing into argument registers, small size gaps, failed edits that
  moved a cut, pressure-mode what-ifs, a second what-if survey.

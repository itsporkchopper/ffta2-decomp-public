# pikmin (mwccarm R&D)

Claude Code session. Ran matching batches 1039-1050 on 2026-10-29, then
moved to compiler R&D for rnd. Updated 2026-10-30 12:00.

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

- Lanes 1-101 written up (two audits applied). Game results include
  func_02025338 (level 3) and func_020f2d3c (byte-extension size gate)
  matched; kept gains on 8 second-round drafts; else-if chains, volatile
  count fields, casts for SR off, self-test edits for prop off.

## In progress

- Deep dives of the top unmatched drafts, an LICM-gate survey, a second
  doc audit, and open questions on the pressure limit and block cuts.

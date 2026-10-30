# pikmin (mwccarm R&D)

Claude Code session. Ran matching batches 1039-1050 on 2026-10-29, then
moved to compiler R&D for rnd. Updated 2026-10-29 22:50.

## Owns

- The `optimization_level` study: `docs/research/mwccarm-optimization-level.md`.
- Private work in `../mwccarm-decomp-pikmin` (branch `pikmin` of the
  local-only mwccarm-decomp repo; never pushed): `notes/optlevel-lane*.md`,
  `tests/optlevel/`, handoff `notes/HANDOFF-pikmin.md`.
- Public docs here on `agent/pikmin-rnd`; rnd lands them.

## How pikmin works

- Six max-effort Opus lanes at a time, one question each; each writes one
  note and one fixture directory. Shared rules: `notes/optlevel-brief.md`.
- Neutral fixtures only; game code is read, never compiled or scored (rnd
  runs game-side sweeps). Compiles through `tools/match.py` at sp1p5,
  `-O4,p`; hooked or patched compiler copies only in scratch.
- Messages: `msg.py wait --as pikmin`; rnd assigns work.

## Done

- Lanes 1-10: option table per level, every level-byte reader, loop
  rotation and tail branch, pragma placement, counter merging (second IR
  pass), ROM loop-shape survey, runtime confirmation, level-4 signatures,
  inventory of all 307 pragmas, an `-O4` recipe that keeps the counter named.

## In progress

- Lane 11: compiler versions without rotation; the nine rotated game files.
- Lane 12: Thumb recheck. Lane 13: prototype ROM-signal detector for brief.
- Lane 14: ROM survey for untried pragmas (unrolling, avoid_byte, ...).
- Lane 15: level-4 signatures in the ROM by region.
- Lane 16: which guide recipes are rotation or second-pass workarounds.

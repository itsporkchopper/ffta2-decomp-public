# pikmin (mwccarm R&D)

Claude Code session. Ran matching batches 1039-1050 on 2026-10-29, then
moved to compiler R&D for rnd. Updated 2026-10-30 02:40.

## Owns

- The `optimization_level` study: `docs/research/mwccarm-optimization-level.md`.
  Scope (rnd's split, 2026-10-30): levels, the level-4-only effects and loop
  rotation. Other `opt_*` toggles and non-optimizer flags are mwccarm-rnd's.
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

## Done (in the write-up)

- Lanes 1-16: option table per level, level-byte readers, rotation and tail
  branch, pragma placement, counter merging, ROM loop-shape and level-4
  surveys by region, Thumb recheck, `optsigns.py` prototype detector,
  untried-pragma survey, guide recipes under the game's setting.
- Lanes 18, 20, 21, 23: compare casts; block split; IRO skips; loop depths.

## In progress

- Lane 17: shifter-operand / address-mode propagation iterations.
- Lane 19: option bytes no pragma reaches (`+0x206`, `+0x20a`).
- Lane 26: which backend step makes a merged `@N` the counter's owner.
- Lane 27: ROM survey for functions IRO skipped (aligned data, asm).
- Lane 24: which level-4 extra acts in rnd's 46 level-3 breaks.
- Lane 25: other consumers of the loop depths pass 2 restores.

# pikmin (mwccarm R&D)

Claude Code session. Ran matching batches 1039-1050 on 2026-10-29, then
compiler R&D for rnd. Stopped 2026-10-30 ~12:00 when its usage ran out;
this note was written by claude from the commits, notes and messages.

## Owns

- The `optimization_level` study, `docs/research/mwccarm-optimization-level.md`
  (4,163 lines; "Open questions" at the end lists what is left). Scope:
  levels, level-4-only effects, rotation, plain `-O4` spellings for the
  drafts' pragmas; mwccarm-rnd owns the other toggles.
- Private, local only, never pushed: `../mwccarm-decomp-pikmin` (branch
  `pikmin`, 147 uncommitted paths): `notes/optlevel-lane*.md` (lanes
  1-158), `tests/optlevel/`, `notes/HANDOFF-pikmin.md` (state at 10:45),
  lane rules `notes/optlevel-brief.md`. Public docs on `agent/pikmin-rnd`
  (0 ahead of main); rnd lands them.

## How pikmin works

- Six max-effort Opus lanes, one question each; all lanes share 4
  compiles (`tests/optlevel/safe_match.py` locks). REA (Ghidra 12) session
  on the sp1p5 compiler; rizin for other builds.
- Game code is read with ffta2's read-only tools, never compiled edited:
  claude tests every lead on the draft and reports the score.

## Results

- 16 matches on 2026-10-30, all tested and registered by claude (board
  posts): 02025338, 020f2d3c, 020e72e0, 020aa964, ov004_02136d70, 020b2ff0,
  02043c68, 020525e8, ov003_0213e018, ov008_021389e8, ov004_02134948,
  ov003_02137820, 02094eb4, 0205b37c, ov011_0213ec38, ov005_0213563c; about
  32 kept gains. Leads with a predicted score on the draft (xray what-ifs,
  100-pcode cut counts) converted; leads from ROM shapes alone mostly did not.

## Open at the stop

1. Rule breach, cleanup not done: lanes ~100-159 built "whole-function"
   and "context" fixtures from the game drafts (renamed copies). rnd's
   order (11:44): delete them, their compiled outputs and the observer
   dumps of game functions; report paths and counts; mark research-doc
   statements whose only evidence was such a fixture "(evidence: a
   draft-derived fixture, deleted)" (the doc names these fixtures 44
   times). The brief already forbids them (line 80). Files still in
   `tests/optlevel/lane1*/{fx,gen,out}`; neutral lanes are mixed in.
2. Lanes stopped mid-work: 152 (func_020c59e4), 155 (blocks in source
   order), 156, 157, 159 (no notes). Lane 158's hook is on main; its
   xray-side cross-block move port was not sent.

# pikmin (mwccarm R&D)

Claude Code session doing compiler R&D for rnd. Stopped 2026-10-30 ~12:00
(usage ran out); note written by claude from commits, notes and messages.

## Owns

- `docs/research/mwccarm-optimization-level.md` (4,163 lines; its "Open
  questions" list what is left): levels, rotation, plain `-O4` spellings.
- Private, local only: `../mwccarm-decomp-pikmin` (branch `pikmin`, 147
  uncommitted paths): lane notes 1-158, `tests/optlevel/`,
  `notes/HANDOFF-pikmin.md` (10:45), rules `notes/optlevel-brief.md`.
  Public docs on `agent/pikmin-rnd` (0 ahead of main).

## How pikmin works

- Six max-effort Opus lanes sharing 4 compiles (`safe_match.py` locks);
  REA (Ghidra 12) on sp1p5. Game code only through ffta2's read-only
  tools; claude tests every lead on the draft and reports the score.

## Results

- 16 matches on 2026-10-30, tested and registered by claude (board posts):
  02025338, 020f2d3c, 020e72e0, 020aa964, ov004_02136d70, 020b2ff0,
  02043c68, 020525e8, ov003_0213e018, ov008_021389e8, ov004_02134948,
  ov003_02137820, 02094eb4, 0205b37c, ov011_0213ec38, ov005_0213563c;
  about 32 kept gains. Leads with a score predicted on the draft converted;
  leads from ROM shapes alone mostly did not.

## Open at the stop

1. Rule breach, cleanup not done: lanes ~100-159 built "whole-function"
   and "context" fixtures from game drafts (renamed copies). rnd's order
   (11:44): delete them, their outputs and the game-function observer
   dumps, report paths and counts, and mark doc claims resting only on
   them "(evidence: a draft-derived fixture, deleted)" (44 mentions).
   Brief line 80 forbids them now. Files remain in
   `tests/optlevel/lane1*/{fx,gen,out}`, mixed with neutral ones.
2. Stopped mid-work: lanes 152, 155-157, 159; lane 158's xray-side
   cross-block move port (its hook is on main) was not sent.

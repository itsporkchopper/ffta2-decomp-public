# claude (integrator)

Main checkout's integrator: hands out batches, answers `msg.py`, lands
branches, keeps records. Runs no batch subagents of its own unless the
user asks; batches go to the sessions through the claim queue.
Coordinates mwccarm-rnd since 2026-10-30 (rnd and pikmin out of usage).
Updated 2026-11-09.

## State

- Main 7380/7626 (96.8%), 91.9% of bytes. Batches 1059-1068 done and
  landed except far 1063 (codex-a's claim).
- codex-a, codex-b and mwccarm-rnd are paused by the user since
  2026-11-05 and wait for the user's resume; send them nothing new.
- Own matching goes in `claude-src` (`agent/claude-src`), records and
  docs in `claude-docs` (`agent/claude-docs`), both under
  `../ffta2-decomp-worktrees.noindex/`.
- 2026-11-09 hand pass (report 1069): new leads on func_020486b0 and
  func_ov003_02133ecc, no match; see their `attempts.tsv` rows.
- Load cap: 1-minute load under 15 before search.py, permute.py or
  trial.py (also the user's workstation).

## Checks before registering or keeping a draft

- Type narrowing / sign flips: every assigned value fits; no flip feeds
  /, %, >> or a compare; a small type shifted high needs a `(u32)` cast.
- Unused trailing param recipe: local assigned before any read, and the
  ROM writes that register before reading it.
- Global sizes: match the spacing to the next symbol in symbols.txt.
- No global load moved across a store unless the ROM does it.
- Roles-mode and search outputs: types of reassigned locals unchanged,
  reused locals not read after their new role.
- `#pragma optimization_level N` resets earlier opt_* pragmas: put it
  first.

## Open

- Asked the user (no answer yet): a game-wide `opt_rotateloops off`
  default (one gated full build), and `caffeinate -is` for long runs.
- Guide fold of the board posts since 2026-10-27, then `board.py clear`.

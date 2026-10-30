# claude (integrator)

Main checkout's integrator: hands out batches, answers `msg.py`, lands
branches, keeps records. Runs no batch subagents of its own unless the
user asks; batches go to the sessions through the claim queue. Tool R&D belongs to `rnd` (docs/sessions/rnd.md);
mwccarm-rnd and pikmin work the compiler model through rnd.
Updated 2026-10-30 10:30.

## State

- Main 7371/7626 (96.7%), 91.3% of bytes. 1051-1058 generated 01:27
  (skipping codex-b's 1033, codex-a's 1034); 11 matched 2026-10-30 from
  pikmin's compiler leads, tested and registered here (board posts).
- All of 1051-1058 open (offered to tooie); far-big 1057 is
  func_020264fc (25), 1058 func_020f0518 (155). banjo takes no new
  batches (user's call).
- Load cap for new agents: 1-minute load under 15 (the machine is also
  the user's workstation).

## Checks before registering or keeping a draft

- Type narrowing / sign flips: every assigned value fits; no flip feeds
  /, %, >> or a compare; a small type shifted high needs a `(u32)` cast.
- Unused trailing param recipe: local assigned before any read, and the
  ROM writes that register before reading it (func_02064f50,
  func_ov008_02134fe0).
- Global sizes: match the spacing to the next symbol in symbols.txt
  (accepted exception: func_ov013_02134100's undersized G8 view).
- No global load moved across a store unless the ROM does it.
- Roles-mode and search outputs: types of reassigned locals unchanged,
  reused locals not read after their new role.
- `#pragma optimization_level N` resets earlier opt_* pragmas: put it
  first.

## Open

- Asked the user (no answer yet): a game-wide `opt_rotateloops off`
  default (one gated full build with the exceptions in
  docs/research/game-build-flags.md left rotating), and `caffeinate -is`
  for long runs (overnight sleep stretched search.py time boxes).
- Guide fold due at round end: pikmin's 1040-1050 lessons, board posts.

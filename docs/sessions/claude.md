# claude (integrator)

Main checkout's integrator: cuts batches, runs its own batch agents (the
user allowed it; Fable only when the user says so in that session),
lands branches, keeps records. Coordinates mwccarm-rnd since 2026-10-30.
Updated 2026-11-23 (evening).

## State

- Paused by the user on 2026-11-23. No agent is running, no claim is
  open, main is clean and pushed.
- Every C function matches (7485/7626, 98.7% of bytes). 247 symbols are
  named. The 141 functions left are hand-written assembly.
- HANDOFF's "Next steps" is the work list: finish the assembly sources
  from `agent/asmsrc` (regenerate on main, do not merge), then verify
  and apply more names, then ask the user about the native target.
- Own docs/tools work goes in `claude-docs` (`agent/claude-docs`), own
  source edits in `claude-src`, both under
  `../ffta2-decomp-worktrees.noindex/`.
- Agent scratch and research from 2026-11-23 is local only, under
  `build/research/` (`scratch-*`, `names/`, `asm-triage-20261123.md`).

## Decisions the user has seen

- `src/main/func_020aa33c.c` holds two functions and defines data.
- `func_020264fc` reads a .data scalar through `extern const`.
- `func_ov003_0213d528` uses six no-code helper locals.
- Naming convention: SDK names as in the SDK, game code
  `Module_VerbNoun`, globals `gCamelCase`.
- Assembly sources (`.s`, mwasmarm) for the asm functions.

## Checks before registering or keeping a draft

- Narrowing / sign flips: every value fits; check the matched callers.
- Reused dead params or helper locals: assigned before every read.
- Extern sizes: never the gap to an interior label.
- `#pragma optimization_level N` resets earlier opt_* pragmas: put it
  first.
- A draft that defines data prints MATCH without proof: only the gated
  build decides.
- Check `$?` of `sh tools/selftest.sh` itself, never through a pipe.

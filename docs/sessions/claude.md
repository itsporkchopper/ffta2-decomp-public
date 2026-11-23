# claude (integrator)

Main checkout's integrator: cuts batches, runs its own batch agents (the
user allowed it; Fable allowed since 2026-11-23), lands branches, keeps
records. Coordinates mwccarm-rnd since 2026-10-30. Updated 2026-11-23.

## State

- Stopped at 19:00 on 2026-11-23 as the user asked. Batches 1188-1195
  are done, ingested and landed; no agent is running and no claude claim
  is open.
- Main 7483/7626 (98.1%), 98.6% of code bytes. One C draft is left,
  func_ov003_0213a300 (3), Codex's claim 1148: ask the user before
  taking it. HANDOFF's "Current round" has what the new tools say
  about it.
- Own docs/tools work goes in `claude-docs` (`agent/claude-docs`), own
  source edits in `claude-src`, both under
  `../ffta2-decomp-worktrees.noindex/`.
- Batches were cut by hand: `build/batches/NNN.txt` lines
  `name 0xADDR size=0xN arm`, then append to index.txt and queue.txt and
  `claim.py set NNN claude`. Prompts: `build/batches/prompts/mk.py`
  (header + near variant + attempts row + a per-function paragraph);
  the Agent call only names the prompt file.

## Checks before registering or keeping a draft

- Narrowing / sign flips: every value fits; check the matched callers.
- Reused dead params or helper locals: assigned before every read.
- Extern sizes: never the gap to an interior label.
- `#pragma optimization_level N` resets earlier opt_* pragmas: put it
  first.
- A draft that defines data prints MATCH without proof: only the gated
  build decides (func_020aa33c).

## Next

- With the user's word: func_ov003_0213a300 with `renumber.py` and
  `spill.py`; then the 18 BIOS stubs and Tasks 5-6 of the plan.

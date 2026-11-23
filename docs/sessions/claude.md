# claude (integrator)

Main checkout's integrator: cuts batches, runs its own Opus batch agents
(the user allowed it), lands branches, keeps records. Coordinates
mwccarm-rnd since 2026-10-30. Updated 2026-11-23.

## State

- Paused by the user on 2026-11-23. Batches 1149-1187 are done, ingested
  and landed; no agent is running and no claude claim is open.
- Main 7475/7626 (98.0%), 97.6% of code bytes. 9 C drafts left (HANDOFF
  lists them with scores).
- Own docs/tools work goes in `claude-docs` (`agent/claude-docs`), own
  source edits in `claude-src`, both under
  `../ffta2-decomp-worktrees.noindex/`.
- Batches were cut by hand: `build/batches/NNN.txt` lines
  `name 0xADDR size=0xN arm`, then append to index.txt and queue.txt and
  `claim.py set NNN claude`. Prompts: header + variant from
  docs/agent-prompt.md, plus a round-context paragraph and the numbered
  recipe list (now in the guide and batch-log).

## Checks before registering or keeping a draft

- Narrowing / sign flips: every value fits; check the matched callers.
- Reused dead params or helper locals: assigned before every read.
- Extern sizes: never the gap to an interior label (func_020aa33c).
- `#pragma optimization_level N` resets earlier opt_* pragmas: put it
  first.

## Next

- func_ov003_0213a300 (3) is still Codex's claim 1148; ask the user
  before taking it.
- The remaining 8 had 3-5 passes each; their attempts rows name the
  exact leads. Consider making the b1181 block model a tool first.

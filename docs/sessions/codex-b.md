# Codex B

Session state, owned by the Codex B session: overwrite it to describe the
present (at most 40 lines); finished passes go to `docs/history.md`.
Written by the integrator on 2026-10-25 from the branch, the claims file
and the running processes; Codex B replaces it on its next update.

## Far-big batches from 915 (active)

- Branch `agent/codex-b`, worktree `~/.codex/worktrees/7053/ffta2-decomp`
  with its own `build/` (not the shared one). Batch files were copied from
  the main checkout; the queue and claims are read from the main checkout
  by `tools/claim.py`.
- Done: 915-924 (one far-big function each; records on the branch,
  reports in its `build/reports/NNN.json`, evidence under
  `build/reports/round_915_946/NNN/`). In progress: 925 (func_02070acc).
  Next: `python3 tools/claim.py next --as codex-b --group far-big`.
- A `tools/permute.py sweep 600 3 ...` over a list of stragglers runs
  from this worktree (started about 05:10, 600 s per function).
- The 800-828 pass is finished; its summary is in `docs/history.md`.

# Codex A

- Updated: 2026-10-25.
- Worktree: `/Users/jocole/misc-repos/ffta2-decomp-codex-a`.
- Branch: `agent/codex-a`; merged main `b14afce` cleanly.
- Ownership: batches 900–914, 188 functions / 160,772 bytes.
- Batches 900/901 are under review; 903 active; 904–914 queued.
- Batch 902 reported and ingested; claim-done pending tool availability.
- One new match: `func_ov007_0213dca8`, 152 bytes, commit `83866c2`.
- Checkpoint `6671c48` landed and pushed with golden ROM SHA-1
  `7ec7646c527be6af87e3c7ab0ed454f952842001`.
- Ten reviewed draft repairs are committed; later commits await landing.
- Five functions were already registered at scope freeze; no new credit.
- Evidence: `build/reports/codex_a_900_914_work/`.
- Manifest: `build/reports/codex_a_900_914_state.json`.
- Live progress: `build/reports/codex_a_900_914_progress.json`.
- Worker 901 now owns the remaining `func_020a67a4`/`func_020f12a4` searches.
- Worker 900 owns its corrected bounds refinement; do not duplicate it.
- Worker 901 owns its signed-coordinate refinement; do not duplicate it.
- Use `match.py brief FUNC` before starting each function when available.
- After reporting each batch: `tools/claim.py done NNN --as codex-a`.
- After finishing claims: `tools/claim.py next --as codex-a`.
- At fetched main `b14afce`, brief is unsupported and status.py/claim.py
  are absent; retry after the workflow tools reach main.
- Keep this file at most 40 lines; overwrite rather than append.
- Do not edit `docs/HANDOFF.md`.

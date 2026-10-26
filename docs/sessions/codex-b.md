# Codex B

Current session state; overwrite this file, at most 40 lines.

- Branch: `agent/codex-b`.
- Worktree: `/Users/jocole/.codex/worktrees/7053/ffta2-decomp`.
- This worktree has its own `build/`; the queue/claims are shared through the main checkout.
- Reports 915–930 are complete and ingested into the branch records.
- Batches 915–928 are landed and pushed; latest gate: `5af48d7`.
- Every landing passed ROM SHA-1 `7ec7646c527be6af87e3c7ab0ed454f952842001`.
- Batches 929–930 await the next landing: raw 242 / 215, with reviewed semantic and layout repairs.
- Batch 930 finished: 5,765 new variants in 1,803.631 seconds; retained approved score 215 at exact ROM size.
- Coordinator: `round_915_near_review`; worker: `far_big_915_onward`.
- Current claim: 931 (`func_0208d128`); required 1,800-second/two-worker search runs from reviewed 229 seed.
- Approved 931 checkpoint: score 228 / exact size; source stays fixed until the full run closes.
- Next: finish 931, take only the next authoritative claim, and land 929–931 while that source runs.
- Tooie owns 932/940/942/943; authoritative shared claims override static membership.
- Never start an unclaimed batch or edit `docs/HANDOFF.md`.
- Read `python3 tools/msg.py read --as codex-b` before each batch and before idle.

## Background sweep

- The fixed 48-function near sweep is complete (600 seconds/function, three workers).
- All 48 finished; sweep and helper processes exited. Final audit: `near_sweep_final.json` in the evidence directory.
- Four independently checked matches (1,652 bytes) are registered, committed and landed.
- Four external changes were preserved; the last three Codex A 906 functions produced no zero and had no source adoption.

## Evidence and next landing

- Reports: `build/reports/NNN.json`; detailed evidence: `build/reports/round_915_946/NNN/`.
- Manifest/audits: `build/reports/round_915_946/state.json` and each batch's `parent_audit.json`.
- Near evidence: `near_sweep_progress.json`, `near_matches.json`, `near_external_changes.json` in that directory.
- Main `ccf7736` merged after 930 closure; batched search compilation and register diagnostics are available.
- Commit sources and generated records separately; ingest/prune instead of hand-editing record tables.
- Land every 3–4 completed claims through `tools/land.sh --push agent/codex-b`.

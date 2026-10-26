# Codex B

PAUSED at user request. Resume only when explicitly instructed.

- Branch: `agent/codex-b`.
- Worktree: `/Users/jocole/.codex/worktrees/7053/ffta2-decomp`.
- This worktree has its own `build/`; the queue/claims are shared through the main checkout.
- Reports 915–931 are complete and ingested into the branch records.
- Batches 915–928 are landed and pushed; latest gate: `5af48d7`.
- Every landing passed ROM SHA-1 `7ec7646c527be6af87e3c7ab0ed454f952842001`.
- Batches 929–931 await the next grouped landing: raw 242 / 215 / 228.
- Batch 930 finished: 5,765 new variants in 1,803.631 seconds; retained approved score 215 at exact ROM size.
- Coordinator and source worker interrupted; no active Codex-B searches or landing.
- Batch 931 finished: 6,726 new variants in 1,808.633 seconds; retained approved 228 at exact ROM size.
- Current claim: 934 (`func_020c670c`); full search finished, approved score 153; report ready, not ingested.
- 929–931 retry landing was stopped on pause; verify candidate/main state before retrying.
- Tooie owns 932/940/942/943; Claude owns 939; 933 was released. Shared claims are authoritative.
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
- Main `bf879b6` merged after superseding the short 934 run; best_raw checkpointing is now available.
- Commit sources and generated records separately; ingest/prune instead of hand-editing record tables.
- On resume: audit/ingest 934, complete its claim, verify interrupted landing, then resume grouped landings.

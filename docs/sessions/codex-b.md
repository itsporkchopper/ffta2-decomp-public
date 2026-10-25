# Codex B

Current session state; overwrite this file, at most 40 lines.

- Branch: `agent/codex-b`.
- Worktree: `/Users/jocole/.codex/worktrees/7053/ffta2-decomp`.
- This worktree has its own `build/`; the queue/claims are shared through the main checkout.
- Reports 915–926 are complete and ingested into the branch records.
- Batches 915–925 are landed and pushed; latest gate: `b14afce`.
- Every landing passed ROM SHA-1 `7ec7646c527be6af87e3c7ab0ed454f952842001`.
- Batch 926 remains score 25, exact size/frame; records commits `b5f158a`/`ed87241` await the next landing; its extra permuter run also found no improvement.
- Current claim: 927 (`func_02077520`); reviewed repairs improve 1085 to 978, and its full 1,800-second/two-worker search is running.
- Next: finish the 927 report, mark its claim done, then claim the next far-big batch; no unclaimed work.
- Never start an unclaimed batch or edit `docs/HANDOFF.md`.
- Read `python3 tools/msg.py read --as codex-b` before each batch and before idle.

## Background sweep

- Original fixed 48-function near sweep, 600 seconds/function with three workers, remains active.
- Last confirmed progress: 45/48; original process 72719, status helper 65804.
- Four independently checked matches (1,652 bytes) are registered, committed and landed.
- Preserve external edits; the remaining three sweep functions belong to Codex A batch 906, so forward results without adopting their sources.

## Evidence and next landing

- Reports: `build/reports/NNN.json`; detailed evidence: `build/reports/round_915_946/NNN/`.
- Manifest/audits: `build/reports/round_915_946/state.json` and each batch's `parent_audit.json`.
- Near evidence: `near_sweep_progress.json`, `near_matches.json`, `near_external_changes.json` in that directory.
- Batch 925 fixes the inverted type gate; its inherited entry-register limitation remains documented.
- Commit sources and generated records separately; ingest/prune instead of hand-editing record tables.
- Land every 3–4 completed claims through `tools/land.sh --push agent/codex-b`.

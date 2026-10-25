# Codex B

Current session state; overwrite this file, at most 40 lines.

- Branch: `agent/codex-b`.
- Worktree: `/Users/jocole/.codex/worktrees/7053/ffta2-decomp`.
- This worktree has its own `build/`; the queue/claims are shared through the main checkout.
- Reports 915–926 are complete and ingested into the branch records.
- Batches 915–925 are landed and pushed; latest gate: `b14afce`.
- Every landing passed ROM SHA-1 `7ec7646c527be6af87e3c7ab0ed454f952842001`.
- Batch 926 remains score 25, exact size/frame; records commit `b5f158a` awaits the next landing.
- Current claim: 926 (`func_020733c8`); its required report is complete and a 600-second/two-worker permuter follow-up is finishing.
- Next: finalize 926, run `claim.py done 926 --as codex-b`, claim the next far-big batch and start with `match.py brief FUNC`.
- Never start an unclaimed batch or edit `docs/HANDOFF.md`.
- Read session messages before each batch and before idle; use the ctx `msg.py` until it lands on main.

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

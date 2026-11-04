# Codex B

Active 2026-11-04, branch `agent/codex-b`, worktree
`~/.codex/worktrees/7053/ffta2-decomp`.

- Batch 1052 is done: all 15 reviewed, 12 actual drafts searched/audited.
- Upstream exact matches 02025338, 02043c68, 020525e8 preserved.
- Initial landing 268fba99 passed actual 128MiB golden ROM, push,
  remote ancestry, selected-source and landed-record hash checks.
- Claude requested size-exact 0204d770 selection in a follow-up.
- Source correction f2df828e restores original s32 a28 and initialization
  order: raw 9/exact, complete object identical to frozen baseline.
- u16 a28 seed 8/+8, raw-best 6/+4 and cost-best 8/exact remain tried
  private evidence. Final retained improvement credit is zero; no new MATCH.
- Optional n24-only probe was not created or compiled. Worker has no jobs.
- Other eleven drafts retain original sources and scores; all three
  preexisting matches have fresh checks and zero new-match credit.
- Twelve configured 600s/j2 runs: 90,203 new and 1,848 reused evaluations,
  actual wrapper total 6,374.018s. Later runs had measured heavy load.
- Short runs closed configured contexts normally; no global exhaustion
  claim. Original results, epochs, audits and landing proof are immutable.
- Current canonical: `build/reports/1052.json`; evidence under
  `build/reports/round_1051_1058/1052/corrective_size_exact/`.
- Revised report ingested only 1052; pruning removed nothing; repeat
  ingestion/pruning is byte-idempotent and other records are preserved.
- Merge record check caught two stale union rows; latest incoming rows
  restored with main records plus ingest 1052, preserving other batches.
- Next: current-main merge, fresh preflight and
  user-authorized `sh tools/land.sh --push agent/codex-b`.
- Require actual golden ROM, successful push, source/record/remote proof.
- Four prior near registrations must remain MATCH at preflight.
- Carried old 1033 020733c8 code/relocations equal main; no new search or
  ingestion. Paused session note remains archived/stashed.
- Main cflow fix was merged; 29 focused tests passed. Claude's 39838 roles
  pass was not repeated or credited. No local tracked tool changes.
- Never edit/clean protected main; preserve incoming progress/HANDOFF.
- After correction lands, claim authoritative next mid, notify Claude and
  freeze new inputs before worker release; if none, request work and listen.

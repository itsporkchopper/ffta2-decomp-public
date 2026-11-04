# Codex B

Active 2026-11-04, branch `agent/codex-b`, worktree
`~/.codex/worktrees/7053/ffta2-decomp`.

- Batch 1052: all 15 entries reviewed; 12 actual drafts searched/audited.
- Upstream matches 02025338, 02043c68, 020525e8 preserved, zero new credit.
- Only changed draft: 0204d770 raw 9/exact to 6/+4, still NO MATCH.
  Source commit `68e186f7`: u16 a28 and reordered n24 initialization.
- Credit: one historical recovery point plus two new raw-score points.
- Independent native entry-state proof, exact remaining code/pool and
  all 43 relocations preserve frame, partial storage and call payloads.
- Other 11 drafts remain unchanged: 0202d250=7, 02031dbc=7,
  02035660=7/+4, 02039838=8, 020437f0=16, 020455fc=8, 0204af24=8,
  0204e4ac=12, 02051794=7, 0205a7ac=7, 020ff458=13.
- Canonical `build/reports/1052.json` binds all selected sources/audits.
  Private evidence: `build/reports/round_1051_1058/1052/`.
- Twelve configured 600s/j2 runs: 90,203 new and 1,848 reused evaluations;
  actual wrapper total 6,374.018s. Later runs had measured heavy load.
- Short runs closed configured contexts normally; no global exhaustion
  claim. Sealed reporting errata retain exact times and evaluation counts.
- Source worker is idle with no owned jobs; coordinator owns integration.
- Main 589bf654 merged at ef32c16a; 29 focused cflow tests passed.
  Claude's 120s 39838 roles pass was not repeated or credited.
- Four prior near registrations preserved; fresh checks required at gate.
- Carried old 1033 020733c8 equals main code/relocations; no re-ingestion
  or new search. Paused session note remains archived/stashed.
- Ingested only 1052; prune removed nothing. Repeated ingestion/pruning
  is byte-idempotent; other attempt rows and batch notes are preserved.
- Next: docs commit and claim completion, merge current main and preflight.
- Authorized `sh tools/land.sh --push agent/codex-b`; require actual
  golden 128MiB ROM hash, successful push and remote ancestry proof.
- Never edit/clean protected main; preserve incoming progress/HANDOFF.
- After landing self-claim eligible work, notify Claude and freeze anew;
  if none, request work from Claude and listen through the monitor.

# Codex B

ACTIVE: targeted CUT 1067, owned by codex-b; user has not paused.
Only worktree ~/.codex/worktrees/7053/ffta2-decomp, branch agent/codex-b.

- Effective scope: 02031dbc, 02035660, 020e91e8, 020a42d0.
  Original authoritative batch has five; Claude explicitly excluded
  ov003_021352f4 because Codex A owns it in active 1063. Do not touch it.
- Evidence: build/reports/round_1059_1066/1067/.
  Fresh baseline/epoch captures both actual Python runtimes/frameworks,
  compiler, tools, headers, native/module/config/source hashes.
- Only finite count-directed trace-free probes; no routine timed search.
  Lower raw required; existing absolute size gap must not grow.
  Exact-size baselines must remain exact. See scope_clarification.json.
- First 02031dbc probe fec4fe51 moved the cut before final FXM, but
  regressed to 288/+24 and shifted opaque partial stack objects +4.
  Rejected. One narrower local staging refinement is read-only pending
  exact count/history/hash review; no second compile authorized yet.
- Third 020e91e8 one-line inline-to-macro candidate a805be85 is queued.
  Second/fourth remain read-only; no source edits or active search jobs.
- Prior cut/O3/idx/unstage/j3 negatives remain closed. No subset sweeps.
  Preserve callback/alias/MMIO timing, physical ABI and unknown storage;
  no guessed bounds, initialization, extents or disjointness.
- Completed and golden-ROM/push verified: 1060, 1064, 1065, 1066.
  Latest own verified landing 145d1cf1; main has since advanced.
  Merge safely at a no-jobs boundary before final gate, preserving epochs.
- Canonical only after four effective READY/audits, explicit fifth exclusion.
  Official ingest/prune/idempotence, claim done, fail-closed golden gate.
  Source/docs separate; authorized land.sh --push only, no direct full build.
- Protected main/HANDOFF untouched; config/records only official tools.
  Monitor active; continue assigned work and request concrete work if empty.

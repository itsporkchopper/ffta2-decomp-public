# Naming campaign

Goal: evidence-backed meaningful names for all functions and variables,
including globals, parameters, locals and understood structure fields.
Conventional loop indices/vector components may remain concise.

Branch agent/naming, base main 06617106. No push authorized.
ROM SHA-1 invariant: 7ec7646c527be6af87e3c7ab0ed454f952842001.

Initial inventory: 7339 anonymous functions,1554 data,741 BSS,4 labels.
460 proposal rows cover458 distinct symbols; broader coverage still needed.

Landing1 ready:
-115 applied symbol names:99 functions/16 globals;4 unsupported rows dropped.
- Main scope: SDK helpers, battle control/unit actors,text,map,save data.
- Tools records3ee20140;src/config ef7d0aec. Semantic+mechanical review PASS.
- Both Python3.9 selftests PASS: build/selftest/naming-landing1.log.
- First evidence119 rows tracked in docs/research/names/verified-2026-11-23.tsv.
- Current worktree:7240 anonymous functions,1548 data,731 BSS,4 labels.
- Full gated landing is next; main still unchanged until gate succeeds.

Queued for next landing:
- C_main_high_01:42 accepted,8 dropped;one Unit_TestFlag collision to resolve.
- D_overlays_01:39 accepted,11 dropped;not applied yet.
- locals_heap:43 parameter/local/field/helper names across13 files,14 examined;
  patch unapplied and source hashes captured. Preserve unknown field meanings.

Plan: resolve collisions,apply only verified names,review and selftest,land
through SHA-1 gate;then continue remaining proposal groups and unproposed
subsystems. Never treat one batch as completion of the whole goal.

Artifacts: build/research/names/naming-pass1/ (inputs,outputs,evidence,patches).
Root alone applies global renames; investigators remain read-only.
Reports: landing1_review.md, A_sdk_01_02_evidence.md, B_main_low_01_evidence.md,
C_main_high_01_evidence.md,D_overlays_01_evidence.md,locals_heap_evidence.md.

# Naming campaign

Goal: evidence-backed meaningful names for all functions and variables,
including globals, parameters, locals and understood structure fields.
Conventional loop indices and vector components may remain concise.

Branch agent/naming; main 205ff056 contains landing1. No push authorized.
ROM SHA-1 invariant: 7ec7646c527be6af87e3c7ab0ed454f952842001.
Initial anonymous inventory: 7339 functions,1554 data,741 BSS,4 labels;
460 proposal rows cover 458 distinct symbols. Broader coverage remains.

Landing1 complete: 115 symbols (99 functions,16 globals),4 drops.
Commits 3ee20140/ef7d0aec/205ff056; selftest/review PASS; fullgate SHA-1 OK,
link 44s (ffta2-decomp-land-20261123-201602.log). Cleared stale asm_ref.

Landing2 ready for gate:
-81 symbols (70 functions,11 globals),19 drops; C1+D1 verified outputs.
-43 scoped parameter/local/field/helper names,13 files changed,14 examined.
-Unit_TestFlagSafe has proven null guard; heap/list changes preserve scope.
-13/13 edited functions MATCH; both Python 3.9 selftests PASS.
-Independent semantic and mechanical review2 PASS (landing2_review.md).
-Commits e0005a89 tools,4337ab45 global names,93a62b27 scoped names.
-Current worktree has 196 applied symbol renames;503 non-placeholder symbols.
-Remaining anonymous:7170 functions,1548 data,720 BSS,4 labels.

Persistent evidence: docs/research/names/verified-2026-11-23.tsv (219 decisions),
SDK/game/table/overlay reports and locals_heap map/evidence in that directory.
Build artifacts and reviews: build/research/names/naming-pass1/.

Queued landing3 (not applied): B2 45 + C2 44 + D2 22 accepted,21 extras.
Deduplicate 02083348: B2 accepts C2's SaveData_GetMetadata name.
Active investigators: B3+B4 (68 rows),C3 (44 rows),sdk_extra_01 (up to60 new).
SDK inputs exclude already completed proposals. All workers read-only;
root alone applies names. No matching-batch claims are open.

Next: gate landing2;canonicalize/review/land queued names;finish original
proposals and extend through unproposed SDK/game domains and scoped names.
Never treat one batch as full goal completion. Other sessions stay paused.

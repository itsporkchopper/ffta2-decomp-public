# Naming campaign

Resumed by user on 2026-11-23. Goal remains meaningful names for all
functions/globals/parameters/locals/fields. No push authorized or performed.
Branch agent/naming; main 2d9a92af contains three successful naming landings.
ROM SHA-1 invariant: 7ec7646c527be6af87e3c7ab0ed454f952842001.

Landed: 327 function/global renames +43 heap/list scoped bindings.
Gates: 205ff056 (115),2bae10fb (81+43 scoped),2d9a92af (131).
Selftests, independent reviews and original-ROM SHA-1 all pass.

Landing4 committed, ready for gate:
-213 globals: B3/B4+C3+60 SDK extras+60 resource data names.
-166 SDK scoped bindings,24 changed files,25 examined (one no-op).
-All25 functions MATCH; both Python3.9 selftests naming-landing4.log PASS.
-Independent review4 PASS; resume revalidation reproduces all7711 paths.
-Commits53bdbb9b tools and c6084392 source; full ROM gate NOT run yet.
-Current tree:540 global renames +209 scoped;847 non-placeholder symbols.
-Remaining anonymous:6903 funcs,1487 data,704 BSS,4 labels.
-Persistent verified TSV:598 decisions,540 accepted; original458 proposals
  reviewed,58 unsupported decisions retain concrete investigation leads.

Queued (NOT APPLIED): vm_extra_01_out.tsv60 names (57 functions+3 globals),
resource_data_02_out.tsv60 names (58 strings+2 pointer arrays).
Resumed investigators:
-name_game_c1: vm_locals_01 patch for up to25 functions (before VM globals).
-name_sdk_1: sdk_extra_02 already has60 rows; finishing evidence/audit.

Artifacts: build/research/names/naming-pass1/ (all inputs,outputs,evidence,
patches,hashes,reviews). landing4_base_commit.txt=2d9a92af.
Tracked evidence: docs/research/names/verified-2026-11-23.tsv and companions.
Next: gate landing4 without push; then combine VM/resources/SDK02 plus
VM scoped patch, preserving separate contexts and identifier-only edits.
Continue beyond original proposals; one batch is not the entire goal.
Other paused sessions remain paused. Matching batch queue is unused.

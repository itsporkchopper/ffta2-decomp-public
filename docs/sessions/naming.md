# Naming campaign

Goal: evidence-backed meaningful names for all functions and variables,
including globals, parameters, locals and understood structure fields.
Conventional loop indices and vector components may remain concise.

Branch agent/naming; main 2bae10fb has first two landings. No push authorized.
ROM SHA-1 invariant: 7ec7646c527be6af87e3c7ab0ed454f952842001.
Initial anonymous inventory: 7339 functions,1554 data,741 BSS,4 labels.

Landed196 global/function names and43 heap/list scoped names:
- Landing1 main205ff056:115 names; review/selftests PASS; SHA-1 OK,link44s.
- Landing2 main2bae10fb:81 names +43 scoped; review/selftests PASS;
  SHA-1 OK,link43s (ffta2-decomp-land-20261123-202719.log).
- Stale shared asm_ref cleared after each successful naming landing.

Landing3 committed, next gate:
-131 symbols (118 functions,13 globals),16 drops; no scoped changes.
-Commits1f48bcef tools,5d71759e src/config; review3 PASS, selftests PASS.
-Canonical alias02083348 uses SaveData_GetMetadata (B2/C2 agree).
-Current tree:327 applied names;634 non-placeholder symbols; anonymous
  counts7052 functions,1547 data,708 BSS,4 labels.
-Persistent verified TSV has366 decisions and327 accepted names.

All original458 distinct remaining proposals have now been verified.
Queued landing4 (not applied):213 accepted names,232 decisions:
-B3+B4:54 accepted/14 drops; C3:39/5; new SDK60; new resource-data60.
-SDK scoped parameter/local/field patch for up to25 functions in progress;
  apply BEFORE global SDK60 renames, using captured source hashes.
-VM extra01 investigator exploring up to60 unproposed helpers.

Evidence: docs/research/names/verified-2026-11-23.tsv and companion reports;
all inputs/outputs/reviews/patches in build/research/names/naming-pass1/.
Only root applies names; workers stay read-only. Matching batch queue unused.
Next: gate landing3; apply/review/test/land queued group; continue beyond
original proposals into SDK/game/resource symbols and scoped names.
Do not declare full goal complete after a batch. Other sessions stay paused.

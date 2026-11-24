# Naming campaign

Goal: meaningful names for all functions, globals, parameters, locals and fields.
No push authorized or performed. Branch: agent/naming.
Main 2339b5d0 contains eleven successful naming landings.
Original ROM SHA-1: 7ec7646c527be6af87e3c7ab0ed454f952842001.

Landing 12 committed and ready for its full ROM gate:
- SDK09 60 + Script07 47 = 107 names (103 functions, four data globals).
- actor_locals_02: 120 bindings in 30 changed registered C owners.
- Root verified every base/proposed hash and patch preflight.
- Independent scoped AST/type/layout/control/reference checks PASS.
- All 30 actor owners MATCH; both Python 3.9 selftests PASS.
- Final tree, semantic and durable review12 PASS.
- Namespace records55dac284; source/config9cdfe3bf.
- Frozen base2339b5d0; landing12_verified.tsv and sources JSON final.

Current tree:1764 campaign symbol names and1848 scoped bindings.
2071 named symbols; anonymous:5893 functions,1412 data,565 BSS,four labels.
Durable ledger:1822 decisions,1764 accepted,58 unsupported with leads.

Math_AcosFx32 returns radians*4096; matrices/quaternions use4096 unity.
Quaternion_InterpolateFx32 preserves nonstandard original lookup conversion;
no Slerp guarantee. Seven frozen dependency hash changes reconcile exactly
to actor120 edits; no Script07 owner overlap. Newest evidence includes it.

Artifacts:build/research/names/naming-pass1 has all reports,patches,hashes,
reviews,manifests. Original failed7 inputs/recovery proofs remain.
Last gate:ffta2-decomp-land-20261124-005451.log,43-second link;asm_ref cleared.
Next: full SHA-1 gate without push, then clear stale asm_ref.
SDK10 and Script08 read-only research active. Other sessions remain paused.

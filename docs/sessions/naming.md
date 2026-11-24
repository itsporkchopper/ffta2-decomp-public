# Naming campaign

Goal: meaningful names for all functions, globals, parameters, locals and fields.
No push authorized or performed. Branch: agent/naming.
Main c7084a11 contains eight successful naming landings.
Original ROM SHA-1: 7ec7646c527be6af87e3c7ab0ed454f952842001.

Landing9 committed and ready for full ROM gate:
- SDK06 60 + Script04 60 =120 symbols (119 functions,1 BSS ownership flag).
- heap_locals_02:149 bindings,30 owners,28 changed/2 no-op.
- All base/proposed hashes and patch preflight verified by root.
- Independent scoped AST/ref/type/order/macro checks PASS.
- All30 heap owners MATCH; both Python3.9 selftests PASS.
- Independent final7711-file/registry proof and durable checks PASS.
- Final semantic review9 PASS; no blocking findings.
- Namespace records38ddcac6; source/config2fed29a6.
- Frozen base c7084a11; final landing9_verified.tsv and sources JSON.

Current tree:1417 campaign symbol names and1365 scoped bindings.
1724 named symbols; anonymous:6228 functions,1421 data,568 BSS,4 labels.
Durable ledger:1475 decisions,1417 accepted,58 unsupported with leads.

Gate8:ffta2-decomp-land-20261124-001122.log,46-second link; asm_ref cleared.
Gate8 added c7084a11 after f2c1f9bd: sole delta four identifier substitutions
in uncompiled SpriteAnim_ReleaseLayer.c.key; SDK investigator verified it.
Naming fast-forwarded; all selected heap .c owner contents were identical.

Artifacts:build/research/names/naming-pass1 contains all reports,hashes,
patches,reviews,manifests. Original failed7 inputs/recovery proofs remain.
Next:full ROM gate without push; clear asm_ref.
SDK07 and Script05 read-only investigations active.
Ambiguous aliases/fields remain unchanged. Other sessions remain paused.

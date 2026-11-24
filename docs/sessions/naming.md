# Naming campaign

Goal: meaningful names for all functions, globals, parameters, locals and fields.
No push authorized or performed. Branch: agent/naming.
Main 3c6d1144 contains nine successful naming landings.
Original ROM SHA-1: 7ec7646c527be6af87e3c7ab0ed454f952842001.

Landing 10 committed and ready for its full ROM gate:
- SDK07 60 + Script05 60 = 120 symbols (115 functions, five globals).
- script_locals_02: 149 bindings, 30 owners, 26 changed/four no-op.
- All base/proposed hashes and patch preflight verified by root.
- Independent scoped AST/reference/type/layout/control checks PASS.
- All 30 script owners MATCH; both Python 3.9 selftests PASS.
- Independent final tree, semantic and durable checks PASS.
- Namespace records e80f0d5f; source/config c2c84003.
- Frozen base3c6d1144; final landing10_verified.tsv and sources JSON.

Current tree: 1537 campaign symbol names and 1514 scoped bindings.
1844 named symbols; anonymous: 6113 functions, 1419 data, 565 BSS, four labels.
Durable ledger: 1595 decisions, 1537 accepted, 58 unsupported with leads.

High-risk proof: CPi_RestoreContext vs public divide-wait wrapper; whole
SDK object extents and CTRDG logo interior alias; forced layer-palette
selection vs disable guarantees; renderer alpha guard; palette LDR/BX alias.
Unknown flags, slopes and mixed-unit fields remain unchanged.

Artifacts: build/research/names/naming-pass1 has reports, patches, hashes,
reviews and manifests. Original failed7 inputs/recovery proofs remain.
Last gate: ffta2-decomp-land-20261124-002444.log, 45-second link.
asm_ref cleared after gate9; clear again after gate10.
Next: full ROM gate without push, then clear stale asm_ref.
SDK08 and Script06 read-only research active. Other sessions remain paused.

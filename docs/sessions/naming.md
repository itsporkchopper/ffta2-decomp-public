# Naming campaign

Goal: meaningful names for all functions, globals, parameters, locals and fields.
No push authorized or performed. Branch: agent/naming.
Main d457ef95 contains ten successful naming landings.
Original ROM SHA-1: 7ec7646c527be6af87e3c7ab0ed454f952842001.

Landing 11 committed and ready for its full ROM gate:
- SDK08 60 + Script06 60 = 120 symbols (117 functions, three data globals).
- actor_locals_01: 214 bindings in 30 changed, registered C owners.
- Root verified every base/proposed hash and patch preflight.
- All 30 actor owners MATCH; both Python 3.9 selftests PASS.
- Independent scoped AST/type/order/control/reference checks PASS.
- Final tree, semantic and durable review11 PASS.
- Namespace records b0f6d32d; source/config f68b4874.
- Frozen base d457ef95; final landing11_verified.tsv and sources JSON.

Current tree: 1657 campaign symbol names and 1728 scoped bindings.
1964 named symbols; anonymous:5996 functions,1416 data,565 BSS,four labels.
Durable ledger:1715 decisions,1657 accepted,58 unsupported with leads.

High-risk proof:115 battle-native pairs/relocations and selected formats;
original hidden ABI forwarding; palette/texture thunks; full64-byte FS key;
NNS player priority order and older-ROM PM behavior. Empty FX_Init omitted.
Payload union/macros, unknown flags/categories and slopes stay unchanged.

Artifacts:build/research/names/naming-pass1 has reports,patches,hashes,
reviews,manifests. Original failed7 inputs/recovery proofs remain.
Last gate:ffta2-decomp-land-20261124-004011.log,45-second link;asm_ref cleared.
Next: full SHA-1 gate without push, then clear stale asm_ref.
SDK09 and Script07 read-only research active. Other sessions remain paused.

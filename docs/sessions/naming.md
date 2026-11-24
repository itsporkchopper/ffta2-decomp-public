# Naming campaign

Goal: meaningful names for all functions, globals, parameters, locals and fields.
No push authorized or performed. Branch: agent/naming.
Main ee613002 contains seven successful naming landings.
Original ROM SHA-1: 7ec7646c527be6af87e3c7ab0ed454f952842001.

Landing 8 committed and ready for its full ROM gate:
- 180 symbols: sound02 60, SDK05 60, game03 60 (158 functions,22 globals).
- sound_locals_02:153 bindings in28 owners (27 changed,1 no-op).
- All28 owners MATCH; both Python3.9 selftests PASS.
- Independent AST binding/type/order/control invariance PASS.
- Full7711-file production byte/path proof,160 moves,registry180 PASS.
- Final semantic review8 PASS; no blocking findings.
- Namespace records81913a17; source/config c8bc1c04.
- Frozen base ee613002; final landing8_verified.tsv, not draft manifest.

Current tree:1297 campaign symbol renames and1216 scoped bindings.
1604 named symbols; anonymous:6347 functions,1421 data,569 BSS,4 labels.
Durable ledger:1355 decisions,1297 accepted,58 unsupported with leads.

Important: actual assembly proves OS_ResetSystem stack switch and
CARD_UnlockRom incoming lockID absent from stale C signatures. Game heap
getters preserve r0 via BL/POP. Preserve all signatures/types/layout/logic.

Artifacts:build/research/names/naming-pass1 contains all reports,patches,
hashes,reviews,manifests. Original failed7 inputs and recovery proofs remain.
Last completed gate:ffta2-decomp-land-20261123-235656.log (47-second link).
Stale asm_ref cleared after gate7; clear again after gate8.
Next:full gated landing WITHOUT push.
SDK06 and script04 read-only investigations active.
Other paused sessions remain paused.

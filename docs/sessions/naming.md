# Naming campaign

Goal: meaningful names for all functions, globals, parameters, locals and fields.
No push authorized or performed. Branch: agent/naming.
Main 9b6377e1 contains six successful naming landings.
Original ROM SHA-1: 7ec7646c527be6af87e3c7ab0ed454f952842001.

Landing 7 is committed and ready for its full ROM gate:
- 217 symbols: sound 60, SDK state 56, SDK functions 60, game state 41.
- 263 scoped sound bindings; all 25 reviewed owners MATCH.
- Both Python 3.9 selftests and independent naming/tool reviews PASS.
- Preflight fix add7f890 prevents filename/object collisions before writes.
- Namespace records 360940bf; source/config ec811a18.
- Interrupted extra101 was fully recovered, then corrected and reapplied.
- OS_UnlockCartridgeAlias preserves the distinct SDK tail alias whose exact
  upstream spelling OS_UnLockCartridge collides with OS_UnlockCartridge.
- Original failed manifests and complete recovery proofs remain in build.

Current tree: 1117 campaign symbol names and 1063 scoped bindings.
1424 named symbols; anonymous: 6505 functions,1421 data,591 BSS,4 labels.
Durable ledger:1175 decisions,1117 accepted,58 unsupported with leads.

Artifacts: build/research/names/naming-pass1 contains manifests, patches,
hashes, independent AST reviews, recovery scripts and byte/path proofs.
Final manifest: landing7_final_verified.tsv; original landing7_verified.tsv
is the frozen failed input. Review: landing7_review.md.
Next: gated landing WITHOUT push; clear stale build/asm_ref; continue naming.
Sound pass02 and SDK pass05 investigations are active (read-only).
Keep types, layout, order and control flow. Other sessions remain paused.

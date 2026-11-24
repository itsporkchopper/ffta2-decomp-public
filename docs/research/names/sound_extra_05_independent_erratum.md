# Sound05 independent additive erratum

Use `sound_extra_05_reviewed.tsv` for application. All original author artifacts remain byte-identical and their complete 1,339-artifact inventory passes. The reviewed input preserves every one of the 23 kind/old/name/action tuples and row order; exactly two reason fields change.

The reasons for `func_02028b74` and `func_02028bbc` incorrectly grouped matrix dispatchers with “BuildMatrices/node-position callers.” Each matrix dispatcher has exactly one incoming ROM reference, from main `EfxTransform_BuildMatrices`: main ARM `0x020288e8`, word `0xeb0000a1`, targets main `0x02028b74`; main ARM `0x02028920`, word `0xeb0000a5`, targets main `0x02028bbc`. Full all-module relocation scanning, instruction decoding and complete caller bodies agree. Both calls pass a matrix output address; later caller operations clear translation and concatenate matrices. No node-position caller targets these matrix dispatchers.

The corrected phrase is “The sole incoming BuildMatrices caller.” This supersedes those two original TSV reasons and the matching reason fields in `sound_extra_05_candidates.json`. The original evidence document already correctly reports one incoming call per matrix dispatcher and needs no semantic rewrite. Its two position-dispatcher entries retain the independently verified matrix-building and node-position callers. Function names, actions, bodies, declarations, output forwarding and default behavior remain unchanged.

Original TSV SHA-256: `35ee18086651bf760c068a4a581681446e971715ec0f717566af0a53c964048b`.
Reviewed TSV SHA-256: `abf3bc8fe778d7457b72229ba24f9557c5496b55358242e93544ed6ecc7ff2c0`.
Exact old/new reasons, source-module-qualified ARM references and preservation hashes are in the accompanying JSON. `sound_extra_05_independent_reason_diff.patch` shows only the two reason changes.

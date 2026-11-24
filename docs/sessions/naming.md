# Naming campaign

Goal active: meaningful names for all functions/globals/parameters/locals/fields.
No push authorized or performed. Branch agent/naming; main72a9f374.
Original ROM SHA-1:7ec7646c527be6af87e3c7ab0ed454f952842001.

Landing16 committed and ready for its full ROM gate:
- SDK13 17 globals + Script11 60 =77 names (58 funcs,19 globals).
- map_locals_01:223 bindings/1055 edits in30 changed registered C owners.
- All base/proposed hashes and patch preflight verified.
- All30 map owners MATCH; both Python3.9 selftests PASS.
- Independent scoped/layout/production/history/semantic/durable review16 PASS.
- Frozen base72a9f374; final landing16_verified.tsv and sources JSON.
- Namespace records688e5f44;source/config13a63bbf.

Current tree:2129 campaign symbol names,2759 scoped bindings;2436 named.
Anonymous:5597 funcs,1375 data,534 BSS,three labels. Registry2407.
Ledger2188 decisions,2129 accepted,59 historical drops/56 unresolved IDs.

Old drop rows248/378 preserved before unique accepted02027de8/020496cc
resolutions. Three total historical duplicate IDs including earlier02027e44.
Accepted-old identifiers remain unique. README/history-aware logic required.

Next SDK14:strong typed member Views/aliases and precise bounded-data route.
Pinned dsd supports explicit data(word/byte[N]) and bss(size=); duplicate
same-address aliases are unsafe in by_address/delink paths. Existing tools
ignore some explicit data sizes/bounds; no config/tool changes made.
Player unresolved-model correction:32 records*36 bytes,not16*72;four-byte
tail still unknown. No accepted owner depends on the older model.
Artifacts:build/research/names/naming-pass1 contains all proofs and metadata.
Next:full ROM gate without push;clear stale asm_ref.
Other sessions remain paused.

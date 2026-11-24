# EFX08 independent reason precision

Mandatory additive correction; all frozen author artifacts remain unchanged. The reviewed TSV preserves all ten kind/old/name/action tuples and row order. Only row5 (`func_0202e9a8` / `EfxNode_Update`) changes its reason.

The original reason suggests an attached-source condition can prevent accumulator advancement. The original ARM first loads/adds/stores node+0x20 at0202ea4c..0202ea54, then derives node+0x24 and performs optional vector work. The attached-source pointer test is later at0202ec04..0202ec0c. Its nonnull path returns at0202ec24, before the scheduled-emission call at0202ec80. Therefore attachment can suppress emission, but does not prevent the earlier advancement/vector work. The original full evidence paragraph already gives this ordering correctly.

Original reason:

> Update active elements with saved successors,advance raw node accumulator unless existing stop/attached conditions prevent it,evaluate optional source vectors and dispatch scheduled emissions. Exact raw return paths,12bit shifts,partial8byte vector copies and subsequent third-component reads remain unchanged;no universal completion or time-unit contract.

Reviewed reason:

> Update active elements with saved successors;after existing stop/limit checks advance the raw accumulator and evaluate optional source vectors,then attached-source state can return before scheduled emission. Exact raw return paths,12bit shifts,partial8byte vector copies and subsequent third-component reads remain unchanged;no universal completion or time-unit contract.

Original TSV SHA-256: `559e8900f12557063bce2748c6b639b247c7d71a7b3bf5353be4b1c8190c5c3a`.
Reviewed TSV SHA-256: `b64c6d29e31a6ef52d28afb1921192d34fe66a58f2de83cb705319cdec0b7b43`.

Use the reviewed TSV as the application/append input and preserve this correction alongside the unchanged original report and all five leads. No name,datatype,layout,logic,ABI or canonical-drop history changes are proposed. The early root observation and its archived Unit row are preserved as unapproved chronology, not authoritative canonical decisions.

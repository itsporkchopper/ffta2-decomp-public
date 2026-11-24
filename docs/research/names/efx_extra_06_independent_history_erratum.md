# EFX06 independent history correction

The frozen EFX06 claim of no research-drop overlap is incorrect. Its zero **canonical** prior-drop-resolution count remains correct: none of these 25 old/new IDs occurs in the canonical ledger. A prior unresolved research lead must nevertheless be recorded explicitly.

`sound_extra_03_unresolved.tsv`, row 11, file SHA-256 `e5af4f0091d299119312c93c06d2b70feae14e76081ce2d54cf58b8b374410ca`, exact row SHA-256 without newline `427d4c29a60bf88493fa00aa6776e5a6e68000d36283295e668f67e1e8495ec2`:

```tsv
func	func_0202f6a8		drop	32entry node key/context reference tracker increment is understood, but exact compound-key and deferred-flag/compaction contract needs full paired2f728/2f804 audit before public retain/release names.
```

The older requirement was a complete paired 0202f728/0202f804 audit. Fresh complete bodies, original ARM intervals and actual activation/node-release/sequence-completion/transform-cleanup consumers now close that research lead. The JSON companion pins every primary source and original ROM interval hash.

- **layout**: 32 eight-byte records at current instance+0x88+0x0c; full key+0, signed context+4, pending bit0 of byte+5, signed16 count+6.
- **add**: Full key and signed-context match increments count before the sentinel test; otherwise first key -1 initializes key/context/count1/pending0. An incoming -1 matching the sentinel context therefore follows the count increment branch. Full table silently returns. New successful node initialization adds a reference; finding an existing node does not.
- **remove**: Stop at first -1. Full key/signed-context match decrements signed16 count. Only zero count with pending bit compacts records and returns0. Other paths return1. No object is freed in this function.
- **request**: Stop at first -1. Compare (u8)stored key against full incoming serial, plus signed context. First match with count0 compacts and returns0; nonzero count marks pending and returns1; absent returns1. No object is freed in this function.
- **compaction**: Both paths copy key/context/count only, omit pending-byte copying, and write -1 to final key. This is original behavior, not repaired.
- **node consumer**: EfxNode_Release unlinks node, releases elements and frees buffer, invokes Remove with full compound key and signed node context; only return0 invokes EfxTransform_ReleaseByKeyAndContext, then node is freed.
- **sequence consumer**: EfxSequence_Update invokes Request on completion. Only return0 visits qualifying command descriptor entries and releases transforms by serial or serial|(subid<<8); command cleanup follows. First-record request and potentially multiple cleanup keys remain distinct.
- **actual cleanup**: EfxTransform_ReleaseByKeyAndContext compares stored u16 key to full incoming key and signed context, unlinks and frees matching current-transform-list records.
- **limits**: Tracker reference/record operations plus conditional downstream transform cleanup are proved. No universal strong-reference, object lifetime, ownership subtype or lossless compaction guarantee. Signed count overflow/underflow, table-full silence, missing-record returns, low-byte/full-key asymmetry, initializer failure and flag omission remain unchanged.

Approve the unchanged AddTransformKeyReference, RemoveTransformKeyReference and RequestTransformKeyRelease names for these observed tracker operations. Removing a reference or tracking record is distinct from freeing a transform-list object; downstream callers perform the latter only on the actual return-value gates. No stronger object-lifetime contract is approved.

The original 25 name/action/reason rows remain approved verbatim; no reviewed TSV replacement is necessary. Preserve the frozen packet, older research row and all five remaining EFX06 leads. Carry this additive correction alongside the original evidence. It corrects `selected_old_history_including_research_drops_overlap=[]`, the corresponding no-overlap prose and the otherwise unexplained earlier dropped-role closure; it does not rewrite canonical history.

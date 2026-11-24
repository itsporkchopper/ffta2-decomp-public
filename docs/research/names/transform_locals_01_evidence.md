# transform_locals_01 scoped identifier proposal

Ready for review against naming-worktree baseline `ec33fe60`, before Sound04/global40 application. The patch changes 35 complete registered main C owners, 168 declaration bindings (52 parameters, 67 fields, 49 locals), and 838 identifier tokens. All 35 owners are productive; no no-op owners are included. No helper type, global function export, global data name, type, declaration order, layout, expression, literal, pragma, macro or control flow is changed.

Patch SHA-256: `69f4a37dffba8f21837ee9e5fb527d36db49b9377dc4b1e01ef37e290480403e`.

Source root: `/Users/jocole/misc-repos/ffta2-decomp-naming`, resolving to `/Users/jocole/misc-repos/ffta2-decomp-worktrees.noindex/naming`. The patch targets the current anonymous `func_ADDRESS.c` exports. Apply this scoped patch first, then the approved Sound04/global40 namespace substitutions and file moves. The pending selector scope is disjoint. Exact owner hashes, immutable base/proposed copies and registered ROM intervals are authoritative if later commit metadata differs.

## Ownership, prior-scope exclusion and provenance

The prefix was unused when selected. Every owner belongs to the ordinary Sound04 transform/resource proposal or the separately approved `func_020290b4` lookup. The coordinator states the independent SDK reviewer approved the ordinary39 names and the exact historical-gap closure. This scoped task uses that approval; it does not revise or erase the old ledger drop.

All 22 prior/pending scoped maps, including `item_selector_locals_01_map.tsv`, were checked. Owner identities are normalized through the actual current registry and the approved pending ordinary39 plus lookup namespace; there is no owner overlap. This normalization accounts for both the current anonymous export and its planned final name. The four Sound04 owners omitted here are `func_02028370`, `func_020285c4`, `func_02029d68` and the large mixed attachment core `func_02029ef0`. No additional file was selected to force a count.

Every selected base is byte-identical to its immutable Sound04 original snapshot. All 131 original Sound04 registered source/header model hashes were freshly checked against both frozen copies and actual current files. Thus this scope starts after checkpoint21 without reinterpreting or silently overwriting an older scoped owner. Current complete C registrations and exact ARM ROM intervals are checked individually; no assembly-selected stale C draft is used.

The model chain is the actual EFX resource0x700 parser, group+0x220 resource table, runtime constructor's descriptor+0xe0, common vector curves, matrix builder and direct matrix consumers. Source/ROM evidence and reference hashes are retained by Sound04 and enumerated in `_reference_hashes.json`. The historical lookup's extra exact ROM instruction/caller proof is included as a reference. All 35 original ROM body hashes are checked independently against the main binary, including the lookup's separately held original proof.

## Resource table and parser bindings

`resources`, `resource`, `resourceIndex`, `kind`, `sizeBytes`, `source`, `payload`, `previousResource`, and `tableState` follow the actual 32-slot table constructor/allocator/copy/bind chain. Allocation at group+0x220 creates 0x80 bytes; table cleanup visits32 entries while auto allocation scans1..31. The descriptor index is at +0x9c and its raw kind byte at +0x9e. These names do not introduce an enum, ownership policy or bounds contract.

The packed resource block at group+0x244 is named `packedTransformBlock` only in the partial record view that actually frees this block; the real resource parser allocates/copies precisely that block before in-place bind. The original branch flag stays `flag`. No borrowed-resource, child or pool-word relationship is named. The resource-state global at 0x02128b64 still has an unproved second word; renaming its one pointer field does not expand the record, name the whole global, or claim its tail.

Copy still allocates/replaces before copying the payload, so a payload may overwrite preliminary allocator metadata. `previousResource` is used only for the original pointer-equality replacement scan after the original free/copy sequence. All signed casts, index masks, zero-slot differences, copied byte counts, relative relocation offsets, missing guards and failures retain their original tokens.

The chunk wrapper's `chunkClass`, `relocationBase`, `chunkBytes`, and `relocationBaseScratch` follow the actual header loads and store to existing relocation scratch. The command parser's `commandId`, `payload` and local `metadataBuffer` describe only its actual switch, payload bytes and fixed64-byte metadata copy. Unknown class contracts, 0x5000 values and 0x540 scratch semantics remain unnamed. Parser call signatures and original omitted/unused arguments are unchanged.

## Runtime list, key and context bindings

The current instance+0x38 record contains head/tail. `head`, `tail`, `transform`, `nextTransform` and `resource` are proved by constructor, append, unlink, update and free consumers. Partial `u8 *`, signed-word, `void *`, one-field table and short record views remain exactly as declared. No layout unification or complete-record claim is made.

Runtime links are +0xe4/+0xe8; bound descriptor is +0xe0; key is a 16-bit field at +0xf4; signed context index is +0xf6. `key` is intentionally broader than command serial: creators use serial, compound and pointer-derived values. `resourceIndex` in the lookup compares the bound descriptor's +0x9c index. `ReleaseByKeyAndContext` compares the existing complete key and context, not a guessed low-byte serial. Key widths, pointer truncation at callers and lack of context filtering in the lookup are preserved.

The runtime constructor retains its unused second argument and raw `s0`/`s1` selector arguments. It appends before path initialization and retains the original failure-without-unlink behavior. Destructor release and sequence-selection reset remain separate implementations. Saved next links, original free order and NULL handling do not change.

`curvesUpdated` names the exact bit at runtime+0xf9: the common curve updater sets it after curve evaluation, while the two-pass list updater clears it and skips records whose curves were already visited. It does not claim matrix completion or lifecycle ownership. The list updater's `void *delta` remains the original pointer-typed ABI placeholder; actual update callers pass numeric0/0x2000 and forwarding reaches the same physical register. No type correction accompanies the clearer parameter name.

## Curve values, matrices and path temporaries

The common evaluator's three vector results become `position`, `rotation` and `scale`, established by their actual uses: +0x80 position is installed as matrix translation, +0x90 feeds `Mtx_BuildFromRotation`, and +0xb0 supplies `MTX_ScaleApply44`. `previousPosition` is the retained prior distinct position used by orientation logic, not a claim of last-frame sampling. `positionFx12` and `positionWhole` are curve-progress values obtained by add/mask/shift12; the names do not assert seconds or frame units. Raw start/limit fields and the position-history selector remain unchanged.

The first matrix becomes `scaledMatrix` and its copy at +0x40 becomes `unscaledMatrix`, because the original code copies before applying scale and writes translation to both. `scaleX/Y/Z` are precisely the three arguments to the scale application. The local `orientationMatrix` is the temporary passed to basis construction/concatenation. The local `v` changes between point and direction representations and is deliberately left unchanged, as are all raw orientation/order/mode bytes.

Linear-path naming introduces only the actual scalar `weight`, bound `resource`, transform parameter and progress field. Its local `a`/`b` temporaries change from endpoints to vectors, so those short names remain. Three/four-point paths name the clearly established endpoint/control/output vector variables by their initial roles; their original in-place vector mutations remain visible. No distance-threshold scalar, interpolation coefficient, lookup formula, unit or spline category is guessed or rewritten. The17-byte partial control-curve views and raw cached-angle fields remain unchanged.

`Curve_InitAttachedPositionState`'s +0x40 word receives `key` and +0x48 bit is `cacheValid`, matching the actual attachment evaluator's cache guard/write. The sentinel word at +0x44 stays `f44`; its further role is unproved. The large mixed attachment evaluator is excluded.

## Hidden ABI, macros and original behavior

The four path-update prologues preserve incoming r1 until the common curve updater. The clearer `delta` parameter names include the originally unused written parameter of the four-point updater, whose physical r1 is nevertheless consumed by the omitted-argument callee. Every original one-argument call remains one-argument. The four-point relocator likewise retains its one written argument to the common relocator, with incoming relocation base forwarded in r1.

Void-declared path initializers retain their physical r0 return forwarding, and the init dispatcher returns the same value. The attached-position wrapper remains the actual `ldr ip,[pc]; bx ip; literal` tail jump. No argument, return type or tail behavior is repaired. `_extra_verify.py` rechecks the exact recorded ROM prologues, call words, forwarding pops and tail-jump words. The AST proof independently preserves written call targets, argument counts and callee/result types for every call expression in every selected owner.

All selected macro-reference counts are zero. Source macro definitions, included-header use and pragmas are unchanged. All unknown flags, subtype selectors, shape/math contracts, packed records, children, pool relationships, tails, mixed views and source oddities remain outside the naming claims.

## Mechanical proof and reproduction

`_plans.py` records per-binding evidence. `_generate.py` selects declarations by Clang ARMv5TE declaration identity and edits only their declaration and linked `DeclRefExpr`/`MemberExpr` tokens. The full pre/post declaration lists, complete reference graphs and call shapes are serialized in `_ast_proof.json`. Offsets are translated through the exact identifier edits; declaration kinds, types, order, all references and all calls remain equal. Shadowing and field/local namespaces are checked by target identity, not text substitution.

An independent lexical scan includes whitespace, comments, character/string literals, numbers and punctuation. Every changed token is a selected complete identifier. Reversing the exact edits reconstructs every original byte. This preserves types, padding, bit widths, array extents, declarations, expressions and control flow. The initial35 hashes, immutable base copies and proposed hashes are included in the manifest and hash TSV.

`_verify.py` independently parses and reconstructs every unified-diff hunk from frozen base copies, checks each original/context line and resulting proposed hash, and runs `patch --dry-run -p1` against the unchanged current sources. All35 files pass without offsets or rejects. `_extra_verify.py` independently compares full ARM record layouts for every base/proposed pair: field/bitfield offsets, nesting, size and alignment. Exact AST type/order and lexical preservation complement the layout signatures stored in `_token_audit.json`.

Repeat read-only checks from the naming worktree:

```
PYTHONDONTWRITEBYTECODE=1 python3 build/research/names/naming-pass1/transform_locals_01_verify.py
PYTHONDONTWRITEBYTECODE=1 python3 build/research/names/naming-pass1/transform_locals_01_extra_verify.py
```

Neither verifier applies production patches or runs matching/full builds. The coordinator owns application, independent review and the final ROM gate. No production source/config/tool/doc edit, Git mutation, build or subagent was performed by this investigator.

## Owner inventory

| Current anonymous owner | Approved future name | Declaration bindings | Identifier edits |
|---|---|---:|---:|
| func_020285f4 | EfxTransformResource_Relocate | 2 | 11 |
| func_02028638 | EfxTransform_Init | 1 | 4 |
| func_02028660 | EfxTransform_InitPath | 2 | 8 |
| func_020286b0 | EfxTransform_UpdateCurves | 14 | 90 |
| func_02028824 | EfxTransform_Update | 3 | 13 |
| func_02028874 | EfxTransform_BuildMatrices | 11 | 89 |
| func_02028c04 | EfxTransformResource_RelocateLinearPath | 2 | 11 |
| func_02028c40 | EfxTransform_InitLinearPath | 2 | 9 |
| func_02028c70 | EfxTransform_UpdateLinearPath | 6 | 21 |
| func_02028db8 | EfxTransformResource_InitTable | 1 | 3 |
| func_02028df0 | EfxTransformResource_ReleaseTable | 2 | 6 |
| func_02028e50 | EfxTransformResource_ClearTable | 1 | 5 |
| func_02028eac | EfxTransformResource_Allocate | 6 | 31 |
| func_02028f60 | EfxTransformResource_Copy | 8 | 31 |
| func_02028fe8 | EfxTransformResource_Bind | 5 | 18 |
| func_02029040 | EfxTransform_InitList | 2 | 4 |
| func_0202906c | EfxTransform_ReleaseAll | 4 | 13 |
| func_020290b4 | EfxTransform_Find | 7 | 19 |
| func_020290fc | EfxTransform_ReleaseByKeyAndContext | 8 | 31 |
| func_02029174 | EfxTransform_Create | 11 | 47 |
| func_020292c8 | EfxTransform_ResetList | 4 | 13 |
| func_02029310 | EfxTransform_UpdateAll | 5 | 25 |
| func_02029408 | EfxTransform_ReplaceResourceReferences | 6 | 18 |
| func_0202943c | EfxTransformResource_RelocateAttachedPath | 2 | 7 |
| func_02029460 | EfxTransform_InitAttachedPath | 2 | 6 |
| func_02029484 | EfxTransform_UpdateAttachedPath | 5 | 14 |
| func_02029574 | EfxTransformResource_RelocateThreePointPath | 2 | 13 |
| func_020295bc | EfxTransform_InitThreePointPath | 4 | 16 |
| func_02029610 | EfxTransform_UpdateThreePointPath | 9 | 65 |
| func_020298c8 | EfxTransformResource_RelocateFourPointPath | 2 | 14 |
| func_0202991c | EfxTransform_InitFourPointPath | 4 | 19 |
| func_02029990 | EfxTransform_UpdateFourPointPath | 10 | 87 |
| func_02029d4c | Curve_InitAttachedPositionState | 4 | 10 |
| func_02030adc | Efx_ParseResourceChunk | 6 | 14 |
| func_02030b1c | Efx_ParseResourceCommand | 5 | 53 |

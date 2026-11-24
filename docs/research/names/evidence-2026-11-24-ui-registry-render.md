# UI registry and render naming evidence

This record preserves the 24 independently approved operation names and one complete 64-byte BSS scratch context. The ordering erratum governs the original report. The retained old table includes one separately closed attachment lead; its other nine leads and six new leads remain open. Scoped evidence is recorded separately when independently approved.

## ui_extra_02_evidence.md

# UI02 whole-operation naming evidence

Author research is complete and awaits independent review. The proposed table contains 24 registered main C functions and one complete 64-byte BSS record. No source, declaration, config, tool, documentation, record, or Git state was changed by this investigation. No native build was run by this investigator.

The initial immutable `ui_extra_02_original/` contains exactly 8,017 files captured at gated checkpoint28 `5614d7e80896476cf570853c3a78c449fa69b03d`. Physical source then was the previous 461 stage plus the exact Unit200 patch and Unit27 aliases. It did not contain UI310 or UI41. Later sources are separately measured: first the approved UI310 patch (39 owners/310 bindings/1,633 tokens), then all 41 reviewed UI01 aliases, including 40 source moves. The current complete 7,711-path production cohort is reconstructed byte for byte from that original capture and these two transformations. The strict hunk replay independently reconstructs all 39 scoped proposed files. HEAD alone is not used as source provenance. The current source is checkpoint29 applied, records ready, and not yet ROM gated29 at this research observation.

Actual current records are 2,975 registry pairs, 2,784 canonical decisions, 35 durable maps and 5,493 primary scoped bindings. Related RecordDecl tags are separate from primary bindings. All 9,945 ordered module/kind/address/size symbol entries across 21 module configs agree with the exact namespace substitution. The full canonical history, including all drops, excludes every proposed old and new name. One earlier noncanonical attachment lead is closed by stronger proof below; this is not a canonical historical-drop resolution. Scoped maps are declaration observations rather than global decisions.

`ui_extra_02_models.json` preserves the first149 complete registered bodies:141 C and eight assembly, with every original source/envelope hash, current source hash, qualified incoming/outgoing references and 21 original module images. There are 157 incoming records and 55 outgoing records for the 24 selected functions, with 203 unique qualified relocation records including scratch/neighbor context references. Original ARM branch displacements and literal words were decoded, rather than equating reused overlay addresses. Seven existing runtime assembly leaves were not requested for decompilation. All eight assembly sources stay assembly and unchanged by this hypothetical mapping.

Root completed the first142 successful compiler-backed briefs: the original 27 owners and 106 contracts plus the priority setter at gated561; two render receivers at 561+UI310/preUI41, whose own bytes equal initial captures; and six matrix/render supports at 561+UI310+UI41. The logs and exact observation stages are preserved. A separate143rd brief at committed114f2c3d covers the additive complete sort finalizer0208a6ec; it is recorded in `ui_extra_02_sort_finalizer_support.json`, leaving the original149-model and141-C receipts byte-exact. The union has150 UI models/142 C/eight assembly. The already established MI_CpuCopy8 assembly contract is an additional reused library receipt, not a newly investigated UI owner or relabeled cohort count. Its exact current/original bytes equal the prior independently reviewed source. The earlier UI01 failed cache-race log is not counted as coverage.

## Per-operation primary contracts

Each row below is backed by its complete registered body, all recorded actual incoming caller bodies and outgoing definitions in `ui_extra_02_semantic_proofs.json`. The model and AST inputs are preserved in `ui_extra_02_original/`, `ui_extra_02_current/`, `ui_extra_02_asm/` and `ui_extra_02_ast/`. These are descriptive game operation names, not guessed SDK identities.

### func_020b1908 → UiObj_InitRegistryAndPool

Clears228-byte registry model,allocates0x1500 bytes for28×0xc0 pool slots,and zeroes that allocation. Does not promise idempotent reinitialization or reset saved render words.

Complete registered source: `src/main/func_020b1908.c`; main ROM `[0x020b1908,0x020b1950)`; body SHA256 `3afad99c60b9651966d0893bb09de29da82f58835ff7b333de989adfb4b39299`. Incoming/outgoing qualified records: 1/5.

### func_020b1954 → UiObj_AddToRegistry

Stores supplied value in first empty one of28 registry slots and increments its count. No duplicate/nonzero validation;returns1 on that branch,0 if full.

Complete registered source: `src/main/func_020b1954.c`; main ROM `[0x020b1954,0x020b199c)`; body SHA256 `58d339436be7dd7bb740347630c7ecec0e250c81fa1f31670171cd0e0fcc0cda`. Incoming/outgoing qualified records: 1/1.

### func_020b199c → UiObj_RemoveFromRegistry

Clears all nonzero matching entries in both28-slot registry/order arrays,decrementing main count for each main-array match. It neither frees nor detaches the supplied object.

Complete registered source: `src/main/func_020b199c.c`; main ROM `[0x020b199c,0x020b1a04)`; body SHA256 `2384c90079e03c85fb2d88022ead32bcd8f3024e6703682352810b4b78281a7e`. Incoming/outgoing qualified records: 1/1.

### func_020b1a04 → UiObj_ReservePoolSlot

Scans28×0xc0 heap-backed pool records for busy==0 and id==0,marks the first by storing index+1 into its id field and returns it;does not individually heap-allocate or fully initialize the record.

Complete registered source: `src/main/func_020b1a04.c`; main ROM `[0x020b1a04,0x020b1a70)`; body SHA256 `e176a274177f85430d73533a5e119bd57e7130b255bd3edd7f17b390bc2e8b24`. Incoming/outgoing qualified records: 1/1.

### func_020b1a70 → UiObj_ComparePriorityEntries

Compares8-byte sort entries by signed priority descending,then stored index ascending;arguments point to entry records,not UI objects or pointer entries.

Complete registered source: `src/main/func_020b1a70.c`; main ROM `[0x020b1a70,0x020b1a94)`; body SHA256 `e43d02549df07049cf0c4a4f00eaa4d8957947d4ae289beaef7c01d3766591b2`. Incoming/outgoing qualified records: 1/0.

### func_020b1a94 → UiObj_RebuildOrderedRegistry

Collects parentless entries first,sorts only that prefix by priority/index,then appends parented entries and rebuilds the28-slot order array. Original surplus caller operand remains.

Complete registered source: `src/main/func_020b1a94.c`; main ROM `[0x020b1a94,0x020b1bc4)`; body SHA256 `d197cabc8201087e806e9d4dae544f5c6f30b3f4274c89ba1f1e19df32665e02`. Incoming/outgoing qualified records: 1/5.

### func_020b1bc4 → UiObj_InitRecord

Zeroes caller-provided record size,sets handler/default object fields and pool/creation bits,initializes embedded element storage and rect,then sends init message using only supplied message words1/2. No allocator or ownership-policy repair.

Complete registered source: `src/main/func_020b1bc4.c`; main ROM `[0x020b1bc4,0x020b1cfc)`; body SHA256 `5da7678540a2122c6bd5c8e5f116ef02e42ec5e8ba1af33581825bbc316ddc29`. Incoming/outgoing qualified records: 1/6.

### func_020b1d90 → UiObj_StepPreorderCursor

Advances shared node indices in preorder;returns traversal cursor separately from visited-node out parameter. Ascends through parents and excludes final root;does not promise a pure/subtree-bounded iterator.

Complete registered source: `src/main/func_020b1d90.c`; main ROM `[0x020b1d90,0x020b1e0c)`; body SHA256 `61468ed12bf95fb8d4eda142318a6066c503718133965c9c7c4c8faef3cf6ddc`. Incoming/outgoing qualified records: 6/0.

### func_020b1e0c → UiObj_StepPostorderCursor

Advances shared indices in postorder,emits visited node via out and returns cursor;final parentless root is not emitted. Original ancestor traversal/reset behavior remains.

Complete registered source: `src/main/func_020b1e0c.c`; main ROM `[0x020b1e0c,0x020b1e98)`; body SHA256 `5dc83c62e3e1d748b18d0acae1ec4080fdea8ebbb7ca6dc15ab96268a971367d`. Incoming/outgoing qualified records: 1/0.

### func_020b1e98 → UiObj_ReleaseRecord

Runs embedded element cleanup and unregisters record,then releases pool mark or heap storage only when original creation bit permits. Borrowed record bytes are not universally freed.

Complete registered source: `src/main/func_020b1e98.c`; main ROM `[0x020b1e98,0x020b1ef4)`; body SHA256 `cb0c6685b1966349020559984e9ff6074401eb7800d63084393cc6cf4237f6d6`. Incoming/outgoing qualified records: 2/3.

### func_020b1ef4 → UiObj_RemoveChildEntry

Removes first matching entry from parent child array by shifting and decrementing count. Does not clear child parent link or attachment flags.

Complete registered source: `src/main/func_020b1ef4.c`; main ROM `[0x020b1ef4,0x020b1f68)`; body SHA256 `3b74f91c6d6db3992578ae03b21b6acbafffdcff091db5592a61b1b04f5aa2d8`. Incoming/outgoing qualified records: 1/0.

### func_020b1f68 → UiObj_ReleaseTreeRecords

Walks existing postorder cursor to clean emitted records,then cleans self and removes self from its saved parent array. Called from Destroy's attachment-bit-clear branch or manager's parentless path;shared indices,ancestor traversal and conditional pool/heap release remain exact.

Complete registered source: `src/main/func_020b1f68.c`; main ROM `[0x020b1f68,0x020b1fdc)`; body SHA256 `3e2cbfe83e99c665dc3441a2d464f3316799909b049042b5fe82552d6165961f`. Incoming/outgoing qualified records: 2/4.

### func_020b204c → UiObj_TestRegistryAbsence

Returns1 when nonzero target is absent from28 main slots. Target0 instead tests that every slot is empty. Preserves sentinel convention rather than claiming ordinary NULL pointer membership.

Complete registered source: `src/main/func_020b204c.c`; main ROM `[0x020b204c,0x020b20b0)`; body SHA256 `fdbbea0e8bc0503ef9a9d1f78860afc9c6ed78c0d7786c30317486d5f22f06ba`. Incoming/outgoing qualified records: 49/1.

### func_020b20b0 → UiObj_SetVisibilityFlag

Writes raw input into object visibility bit2 with NULL guard;actual SetVisible,transition completion and renderer consumers establish role. No Boolean normalization or automatic attachment is added.

Complete registered source: `src/main/func_020b20b0.c`; main ROM `[0x020b20b0,0x020b20d0)`; body SHA256 `e933689d880978fd556e483a3cf11ed39aaa6000183207acd46fc257add5df10`. Incoming/outgoing qualified records: 2/0.

### func_020b20d0 → UiObj_AttachChild

For unattached non-NULL child,conditionally appends to parent when capacity<4,then always stores parent and attachment/dirty bits. NULL parent attempts registry insertion. Capacity/full-registry quirks and void ignored-result ABI remain.

Complete registered source: `src/main/func_020b20d0.c`; main ROM `[0x020b20d0,0x020b2148)`; body SHA256 `5c2a13d46748bf2a6da4cd99ce6b99e02a28704c1eb31038457310c5d109bb9a`. Incoming/outgoing qualified records: 3/1.

### func_020b2148 → UiObj_BeginVisibilityTransition

Begins show/nonzero or hide/zero transition using actual ShowTree/HideTree callers,sends corresponding lifecycle message and updates timer/slot state. Raw descriptor/state bytes,unsigned reversal arithmetic and table indexing remain exact.

Complete registered source: `src/main/func_020b2148.c`; main ROM `[0x020b2148,0x020b2380)`; body SHA256 `91ba460277004f5dd45db5e36b7b7e67af5603e8366ea6cfadc3dd8243fc9771`. Incoming/outgoing qualified records: 3/9.

### func_020b2380 → UiObj_PollVisibilityTransition

Advances selected transition from shared counter,updates coefficient and sends completion message. NULL returns1;inactive0xff path returns0;returns1 when completion occurs,so not a general IsDone predicate.

Complete registered source: `src/main/func_020b2380.c`; main ROM `[0x020b2380,0x020b249c)`; body SHA256 `ef1e6c14c06e12f66beae0e8a245eefadf9b8405e9bcb1a8db01bd3951737c00`. Incoming/outgoing qualified records: 1/5.

### func_020b249c → UiObj_SortChildrenByPriority

Bubble-sorts existing child entries by signed draw priority descending;equal priorities retain their order. Original count/null-child assumptions remain.

Complete registered source: `src/main/func_020b249c.c`; main ROM `[0x020b249c,0x020b24fc)`; body SHA256 `e4aac5c490ac2393edb9a9ddded0e6abc398805abdb52b3d6e1613a203068306`. Incoming/outgoing qualified records: 1/0.

### func_020b24fc → UiObj_ConfigureTransitionSlot

Configures one of two existing transition slots from a descriptor;NULL or zero first halfword disables it. Copies remaining halfwords/one-bit flag unchanged,without inferring coordinate units or modulation policy.

Complete registered source: `src/main/func_020b24fc.c`; main ROM `[0x020b24fc,0x020b2574)`; body SHA256 `61745dcc1e87e888156e0cc6966deec61220718516188fab2da13b4b2c4a01c8`. Incoming/outgoing qualified records: 6/0.

### func_020b2574 → UiObj_ConfigureTransitions

Configures slots0/1 from two8-byte descriptors,or disables both when source is NULL. No new descriptor layout or policy labels.

Complete registered source: `src/main/func_020b2574.c`; main ROM `[0x020b2574,0x020b25c8)`; body SHA256 `db324f00f097a6e3540256ff90690de8a5f85e773e99f189e6387580f949f286`. Incoming/outgoing qualified records: 53/4.

### func_020b2844 → UiObj_SendControlEvent

Dispatches three-word message{13,eventCode,value} through actual handler. All observed list/confirm/cancel/page/control notifications establish generic control-event role,not an exclusive input or selection category.

Complete registered source: `src/main/func_020b2844.c`; main ROM `[0x020b2844,0x020b286c)`; body SHA256 `2a88514ea0453ff1a482923e33f45dbd3eb25cc0e5f7bdabe13fc466fe20314b`. Incoming/outgoing qualified records: 11/1.

### func_020b286c → UiObj_SetXYScaleF32

Stores signed12-fraction fixed result from input float with original positive/negative rounding;actual renderer writes it as both X/Y matrix-scale operands and uses0x1000 for Z. Mixed caller u32/float declarations and32-bit soft-float forwarding stay exact.

Complete registered source: `src/main/func_020b286c.c`; main ROM `[0x020b286c,0x020b28c4)`; body SHA256 `083d804e77da0029dd65a0356fff3cc38455e758c6d1004e1252408cf873445e`. Incoming/outgoing qualified records: 2/6.

### func_020b2910 → UiObj_SaveRenderCounters

When object/context exist,saves context+0x38 and+0x34 into separate global words0/8;actual rendering decrements context+0x34 by100 and increments context+0x38 by1. No coordinate-unit or geometric-bound claim.

Complete registered source: `src/main/func_020b2910.c`; main ROM `[0x020b2910,0x020b293c)`; body SHA256 `ff7782db8c7b264c9fbeac542eb0d4259412283729e6617860bf70732598f59f`. Incoming/outgoing qualified records: 3/1.

### func_020b293c → UiObj_RestoreRenderCounters

Restores those saved words to context+0x38/+0x34,leaving the interleaved pool pointer untouched. NULL/context guards and raw types preserved.

Complete registered source: `src/main/func_020b293c.c`; main ROM `[0x020b293c,0x020b2968)`; body SHA256 `04be72cadd653478d6ea623e4e427d2f2ac0c78fd42e0e2568bd0bc7f214929f`. Incoming/outgoing qualified records: 4/1.

### data_02130f58 → gUiRenderScratchContext

Complete64-byte shared render scratch record:48-byte matrix plus16-byte header/counters/attributes;actual B64/E68 layouts and live bytes+0x3e/+0x3f close all bytes. All21-image literal scan,all-kind bounds and cross-owner Gview aliases proved;neighbor12-byte pool/saved-word record remains anonymous.

## Lifecycle and hierarchy limits

The pool is an actual heap-backed allocation of 0x1500 bytes divided into 28 records of 0xc0 bytes. ReservePoolSlot writes a nonzero slot id before returning, distinguishing reservation from a passive search. InitRecord clears caller-supplied storage; it does not allocate it. ReleaseRecord first performs embedded-element cleanup and registry removal, then conditionally clears a pool mark or calls Mem_Free according to original creation/busy bits. A borrowed record is not universally freed. RemoveChildEntry shifts the parent's first matching array entry but does not clear the child's parent or attachment flags.

AttachChild's full parent array does not prevent subsequent child-parent and flag writes. NULL parent attempts registry insertion with its result ignored. No capacity, successful insertion, ownership or lifetime guarantee is introduced. This was the exact missing whole-tree contract in UI01's old noncanonical hold. It is now supported by the complete init/reserve/attach/visibility/traversal/cleanup/registry chain, actual constructors and tree callers. All ten old hold rows remain verbatim in `ui_extra_02_prior_holds_verbatim.tsv`; the attachment row is separately hash-pinned in the partition and semantic proof. The other nine remain held without changed prose.

Preorder and postorder cursors share mutable indices in the records. Returned cursor and visited-node output can differ. They ascend through parent links; they are not pure, reset-on-entry or generally bounded to a starting subtree. Postorder does not emit its final parentless root; ReleaseTreeRecords explicitly cleans self afterward. Destroy invokes it on the attachment-bit-clear path, while the registry manager has a parentless path. The original HideTree caller calls the handler on returned cursor `o` after checking `out`, rather than replacing that operand with `out`. This quirk remains literal.

TestRegistryAbsence preserves two contracts: nonzero target tests absence, while zero target tests the entire array for emptiness. AddToRegistry has no duplicate/nonzero guard. RemoveFromRegistry clears all nonzero matches and changes the main count per match. RebuildOrderedRegistry sorts only the parentless prefix by signed priority descending then stored index ascending; parented entries follow. The constructor and registry manager's original surplus operands are unchanged.

## Transition, event and arithmetic limits

ShowTree supplies nonzero mode and HideTree supplies zero mode to BeginVisibilityTransition. Original lifecycle message numbers, state bytes, one-bit slot flag, timer arithmetic, unsigned reversal and table indexing are preserved. PollVisibilityTransition returns one for NULL or completion on this call, but zero for already inactive 0xff; no general IsDone promise is made. Transition descriptor remaining fields, interpolation policy and units stay unnamed.

SendControlEvent constructs exactly {13,eventCode,value}. Its list, confirm, cancel, page, help and control callers include programmatic changes, so the name is generic rather than exclusively input or selection. VisibilityFlag is supported jointly by the public SetVisible path, completion clearing and renderer visibility-bit consumer; the raw assignment is not Boolean-normalized.

SetXYScaleF32 consumes the physical float bits in r1, multiplies by4096.0F, applies the original signed half-unit rounding path, converts to signed integer and stores +0x64. Actual renderer writes the stored value twice to the matrix-scale FIFO, for X and Y, then writes 0x1000 for Z. One caller's u32 prototype is preserved as raw soft-float bits; no conversion or prototype repair is proposed. The hardware port and write order are independently confirmed by pinned official libnds [video register definitions](https://raw.githubusercontent.com/blocksds/libnds/9137f1fe4cb427b17cd369cefa4e5df015fe9c6e/include/nds/arm9/video.h) and [matrix scale implementation](https://raw.githubusercontent.com/blocksds/libnds/9137f1fe4cb427b17cd369cefa4e5df015fe9c6e/include/nds/arm9/videoGL.h). The [fixed point conversion macros](https://raw.githubusercontent.com/blocksds/libnds/9137f1fe4cb427b17cd369cefa4e5df015fe9c6e/include/nds/arm9/math.h) provide an additional representation check. No libnds API identity for the game function is asserted.

Save/RestoreRenderCounters copy context+0x38/+0x34 to/from separate global words0/8, leaving the intervening pool pointer word4 unchanged. Actual rendering increments +0x38 by1 and decrements +0x34 by100; other callers aggregate max/min. This proves bookkeeping counters, not one geometric coordinate system or units. Earlier unsealed Extrema names and all first 141 AST pairs are archived under `ui_extra_02_drafts/01_render_extrema_wording/`. Six affected C projections were freshly replayed with Counters; 135 identical projections were retained. The initial counter naming chronology is not relabeled.

## Complete scratch-context ownership and aliases

The all-kind interval is main BSS 0x02130f58..0x02130f98, exactly64 bytes. The next named symbol is gUiResourceBatchPool. There are no same-address alternate owners, interior configured symbols or sized-parent containment. A scan of every aligned original word in all21 images finds only the qualified main literal at0x020b2fe8 pointing into this interval, and the sole configured direct reference agrees. This includes literal/interior analysis, not just a next-anonymous-symbol estimate.

Every byte is modeled: [0,48) matrix words; [48,50) and [50,52) two header halfwords; [52,56) and [56,60) two render counters; bytes60/61 inherited attributes; bytes62/63 live per-element attribute products. The latter two are written and read in func_020b13b4 and are not inferred padding. Three actual C record models give size64/alignment4; the renderer's stack entry is pointer4+context64=68 bytes, also explicit in original ARM. The registered MTX_Copy44To43_ assembly copies twelve words, and G3_MultMtx43 submits48 bytes.

A critical alias crosses a different configured owner: C G based at0x02130f4c has a76-byte composite view, although its configured interval is only12 bytes to the scratch base. G offsets0x3c/0x3e/0x40/0x44/0x48/0x49 map to scratch offsets0x30/0x32/0x34/0x38/0x3c/0x3d. This does not grant the12-byte owner76-byte storage. That neighbor stays anonymous. The renderer temporarily places a pointer to scratch storage at object+0x44 during actual messages10/11, then clears it; this is scratch use, not a persistent object-owned allocation. The initial unsealed message11/12 guess was corrected from original literal arrays and preserved in `ui_extra_02_draft_precision_history.json` and the prior observation copy.

The separate registry interval0x02130fc8..0x021310b0 is232 bytes, while the actual two28-pointer arrays plus count and clear cover228. Its unexplained final4 bytes remain held rather than called padding or assigned scalar-only ownership.

## Original ABI and hypothetical identifier-only validation

`ui_extra_02_abi_proofs.json` records87 exact original ARM words and complete envelope identities. InitRecord's fifth/sixth operands occupy entry SP/SP+4 and observed current SP+32/+36 after its push/local area; only source message words1/2 are copied. Sort comparator operands point to8-byte entries, with signed halfwords+4/+6. Attachment capacity and unconditional link writes, cursor/output distinction and NULL sentinel behavior are independently checked.

The matrix receiver performs BL func_0203c118 then BL G3_LoadMtx44 with zero C actual operands. The getter physically returns the projection pointer0x02128f50 in r0; the following literal LDR ip/BX ip adapter retains that r0. The actual G3_LoadMtx44 definition consumes the pointer. These underdeclared calls, raw return types, stack/register conventions and every original qualifier/control expression remain unchanged.

The first141 complete current C models and hypothetical final aliases have identical canonical AST declarations, references, types, record layout, ordering, control, calls and literal values:13,114 reference edges,2,215 calls,245 macro references and297 identifier token edits. Expanded tokens and macro free captures agree after inverse aliasing; string literals and nonidentifier bytes are never normalized away. The additive sort finalizer has34 reference edges/four calls/zero selected identifier edits, giving142 C models with13,148 references and2,219 calls in total. Its insertion loop shifts size-byte entries while the same comparator returns negative, closing the full callback receiver chain. All eight original UI assembly models remain unchanged. Portable source/header/config/directory and object path checks include casefold, draft/assembly same-owner occupancy, every existing identifier and all21 module namespaces. No source patch is part of this whole-operation proposal.

## Holds and handoff

There are15 concrete remaining rows: nine unchanged prior UI01 holds plus three opaque functions from the current27-owner reconnaissance, two incomplete neighboring BSS intervals and the tiny metadata-only unbriefed function. No quota filling or empty-stub naming is proposed. All unresolved flags, policies, descriptor semantics, bias units, tails and original API omissions remain unchanged.

The full inventory contains author inputs, immutable original/current/hypothetical sources, primary headers, AST/layout/token outputs, complete original disassembly/envelopes, archived real draft receipts and separately copied current records. Ongoing independent-review outputs are excluded from this author boundary. `ui_extra_02_final_metadata.json` pins the authoritative core and inventory; independent approval and Root's later native/ROM checks remain separate.

The coordinator later reported committed checkpoint29 HEAD `114f2c3d951d680d657fd9425b0fbd88f0131298` with source bytes unchanged. `ui_extra_02_head_notice_addendum.json` records that notice separately; the initial capture stays at561. Full final source remeasurement is in `ui_extra_02_final_cohort.json`.

## ui_extra_02_report.md

# UI02 research result

24 function operations and one complete64-byte scratch context are supported for independent review. Fifteen explicit leads remain held. No production edits, Git operations or native builds were performed.

Initial gated561 capture and later exact UI310+UI41/current-record stages are kept separately. The immutable149-body/141-C base plus one additive sort-finalizer body (150 UI models/142 C),203 selected relocation records and87 critical words pass, including the six replayed Counters spellings. The attachment hold is a separately documented noncanonical closure; no canonical drop is reopened.

Use the final metadata and inventory to identify the sealed input boundary. Full operation and ownership evidence is in ui_extra_02_evidence.md and the linked JSON proofs.

## ui_extra_02_independent_report.md

# UIExtra02 independent review

PASS for the exact reviewed 25-row table: 24 main C function aliases and the complete 64-byte BSS `gUiRenderScratchContext`. All names, kinds, actions and row order are unchanged. One fifth-column reason is corrected; no names are fixed or dropped. This review approves no scoped binding packet and applies nothing.

`func_020b1a94` collects the parentless prefix, appends parented entries to its temporary array, then calls the sorter with only the saved parentless count. The original reason placed sorting before the append. The additive erratum pins the complete original ARM order and the original/reviewed table digests. Frozen author evidence and TSV remain verbatim historical records.

All 11,559 enclosing author artifacts and every authoritative component hash pass independently. The 8,017 initial raw files remain exact. All 7,711 current production paths reconstruct from gated561 plus the exact UI310 patch and reviewed UI41 substitutions; they also match the independent checkpoint29 final proof. No UIExtra02 alias or field patch has been applied. Both actual `python3` and `/usr/bin/python3` invocations resolve to Apple Python3.9.6 and produce identical source, ROM, declaration, reference, control, call and layout results. No author validator was imported or executed.

The original 149 models/141 C/eight assembly receipts remain immutable. One separately briefed sort finalizer yields 150 distinct UI models/142 C/eight assembly; the reused MI_CpuCopy8 library leaf remains outside that count. The complete original NDS header/FAT/autoload extraction establishes all21 images, all9,945 ordered symbol bounds,157 incoming plus55 outgoing records and203 unique qualified original relocation edges. Three finalizer BL targets and its indirect comparator operands are also checked. All87 ABI instruction words match the ROM. All143 distinct successful brief observations were checked before owner-body investigation; no additional brief was required.

Fresh whole-model Clang comparisons cover142 complete C pairs,13,148 declaration/member reference edges,2,219 calls and297 projected identifier edits. ARM numeric offsets/size/alignment, canonical types, declaration order, call operands, literal values, operators, branches, reference targets, macro captures, and exact lexical reversal agree. Expanded token kinds, spellings and flags agree in both Python3.9 runs. There are245 expression-begin macro-reference edges and219 macro identifier-spelling edges; a member expression may begin in an expanded base while its member spelling lies outside that macro. Both definitions retain the complete reference graph. The only helper adjustment maps Clang's nondeterministic parentDeclContextId values to their exact declaration ordinals. No parent edge is discarded.

The whole64-byte scratch interval is bounded by every symbol kind and the next BSS owner at02130f98. There is no interior symbol or containing sized parent. A complete21-image aligned literal scan finds only its actual020b2fe8 base reference. Actual matrix-copy stores cover bytes0..47; cross-base G fields initialize header48..61; actual renderer STRB instructions write live bytes62/63. Fresh ARM layouts establish a64-byte B record and68-byte stack E record. The separate12-byte owner at02130f4c does not own its76-byte C composite view, and the232-byte registry with only228 proved bytes stays anonymous. No padding or scalar-only ownership is inferred.

Original instructions return02128f50 in physicalr0 from0203c118, then call the zero-C-operand G3_LoadMtx44; its LDRip/BXip preservesr0 into the actual FIFO sender. All mismatched and omitted C declarations remain unchanged. The float scale input is stored as signed12-fraction fixed point; actual0400046c writes select X/Y factor and Z4096. Pinned primary libnds register definitions and write ordering confirm that interpretation without claiming an SDK API identity. Saved render counters retain mixed100/1 bookkeeping; no coordinate, geometric-bound or uniform-unit guarantee is asserted.

Every operation was assessed from its complete body, producers, callers and original ARM. Registry insertion preserves zero/duplicate quirks; attachment still sets child parent/flags after a full-capacity branch; removal does not detach or free. Preorder/postorder retain shared indices, distinct cursor/output values and ancestor/root behavior. Tree release retains actual conditional pool/heap ownership and can ascend beyond an initial subtree. Poll completion remains a pulse rather than a stable IsDone predicate. Unknown flags, descriptor fields, numeric states, timing arithmetic, raw widths, prototype omissions and failure behavior remain exact.

Canonical history has2,784 rows:2,697 unique accepted IDs/names and87 historical drops/83 unresolved IDs. The four earlier canonical resolutions remain unchanged; no new canonical exception exists. The prior noncanonical UI01 attachment hold is preserved byte-for-byte and closed only by the stronger four-child/full-capacity/unconditional-link contract; it provides no storage-ownership guarantee. All ten old hold rows are retained as historical evidence; nine remain open, and all15 current leads remain exact. The real old Extrema25/141-C archive contains1,166 verified artifacts. Exactly six later C replay sources differ only by the two unsealed Extrema→Counters spellings. The provisional message11/12 guess is explicitly superseded by original literals10/11.

All35 durable maps/5,493 primary rows are unchanged and disjoint from these owners. The two complete namespace passes inspect4,417 then4,418 decision tables and1,917 then1,918 binding observations. The late new table is a disjoint unapproved Unit20 proposal. One separate pending UI scope map changed148→146 rows; both exact byte stages and its actual author archive are preserved as observations, not prior landed bindings, global decisions or scope approval. Earlier same25 draft reason snapshots are explicitly distinguished from accepted decisions. Names-only projection and exact inverse cover all7,711 production paths, all24 source moves,122 rewritten files, the25-pair registry append, all non-name config fields and portable source/header/object/directory/casefold collisions. New names are absent from the complete current source/header identifier namespace.

Required durable copies are enumerated by exact filenames, bytes and digests in ui_extra_02_independent_durable_requirements.json. Preserve the full original author evidence/report, this full report, both current and old lead tables, the mandatory reason erratum and all history/ABI/object companions. Original author artifacts, current production, registry, canonical records, config, documentation and Git were never modified. No native/full build or ROM gate was run by this reviewer. Checkpoint29's gate is an external coordinator result, not a result of this review.

## ui_extra_02_independent_erratum.md

# UIExtra02 required reason correction

The 25 proposed names, kinds, actions and order are unchanged. Only `func_020b1a94`’s fifth-column reason is corrected. The frozen original TSV and evidence remain historical records.

The original reason says the parentless prefix is sorted before parented entries are appended. Actual source and original ARM first collect the parentless prefix, save its count at `0x020b1b04`, then append parented entries at `0x020b1b1c..0x020b1b50`. The sort call occurs afterward at `0x020b1b70`, using only the saved prefix count. The final ordered array still contains the sorted parentless prefix followed by parented entries.

The additive insertion finalizer at `0x0208a6ec` copies an entry into temporary storage, shifts preceding entries while the actual comparator is negative, then inserts it. Its three `MI_CpuCopy8` calls use physical r0=source, r1=destination, r2=byte count. The original quicksort and finalizer remain unchanged.

Original TSV SHA-256: `dcaeb2b8f97b019010545f63411abfa29054336b475fa81cccbb43712f903569`. Reviewed TSV SHA-256: `4e44fd467dc6eaa2d762c5ae461d1fedfe335d25edcb5a3c68061e4c03209a90`. Only the reviewed TSV is approved for later application after the independent final verdict. The original evidence operation paragraph must be read with this correction. No code, ABI or ownership change is proposed.

## ui_extra_02_unresolved.tsv

```tsv
func	func_020b31e8	func_020b31e8	drop	Controller callback is a no-op/Stub_ReturnZero dispatcher; callback position alone does not establish a useful complete operation.
func	func_020b3ce8	func_020b3ce8	drop	Returns totalColumns*verticalScroll only, omitting horizontal offset; a general viewport-base index name would overclaim.
func	func_020b3a44	func_020b3a44	drop	Selection/window correction includes asymmetric quotient assignment; retain exact policy until full producer/consumer closure.
func	func_020b3c50	func_020b3c50	drop	Selection backtracking does not establish a universal clamp for invalid/empty ranges.
func	func_020b3990	func_020b3990	drop	Combines style-dependent height/minimum rows with item-count forwarding; policy remains unresolved.
func	func_020b1834	func_020b1834	drop	Resets field14 only in kind3 nodes; semantic meaning of field14 is not established.
func	func_020a391c	func_020a391c	drop	Writes raw file header byte3; pointer-valued context reaches its u8 operand, no proved header/enum meaning.
func	func_020a3250	func_020a3250	drop	Texture data setup/transfer preparation has unproved format/category/flag branches; no subtype label.
func	func_020a4d00	func_020a4d00	drop	Cell intersection predicate is referenced by drawing; exact standalone geometry contract is outside the fixed briefed partition.
func	func_020b18e4	func_020b18e4	drop	Embedded-header bit toggler depends on unknown func_0208ac10 return==3 policy;no proved meaningful operation label.
func	func_020b28c4	func_020b28c4	drop	Returns (elementCount+1)*100 minus object counter+0x70;Auction sprite consumer does not establish bias/unit policy.
func	func_020b28f0	func_020b28f0	drop	Returns object counter+0x74 minus1500;world-map effect consumer does not establish general bias/unit contract.
bss	data_02130f4c	data_02130f4c	drop	Complete12-byte interval mixes saved counter,pool pointer,saved counter. Composite C G view spans into separate64-byte scratch context;pointer-only or76-byte owner name unsupported.
bss	data_02130fc8	data_02130fc8	drop	Configured232-byte interval has actual228-byte registry/order/count model and clear. Last4 bytes lack primary owner proof;do not infer padding.
func	func_020b1950	func_020b1950	drop	Four-byte registered body was metadata-only and unbriefed for operation identity;no adjacency/empty-stub label.
```

## ui_extra_02_independent_retained_ui01_holds.tsv

```tsv
func	func_020b31e8	func_020b31e8	drop	Controller callback is a no-op/Stub_ReturnZero dispatcher; callback position alone does not establish a useful complete operation.
func	func_020b20d0	func_020b20d0	drop	Shared hierarchy attachment has a four-child capacity branch followed by unconditional parent/flag updates; separate tree contract, no ownership guarantee.
func	func_020b3ce8	func_020b3ce8	drop	Returns totalColumns*verticalScroll only, omitting horizontal offset; a general viewport-base index name would overclaim.
func	func_020b3a44	func_020b3a44	drop	Selection/window correction includes asymmetric quotient assignment; retain exact policy until full producer/consumer closure.
func	func_020b3c50	func_020b3c50	drop	Selection backtracking does not establish a universal clamp for invalid/empty ranges.
func	func_020b3990	func_020b3990	drop	Combines style-dependent height/minimum rows with item-count forwarding; policy remains unresolved.
func	func_020b1834	func_020b1834	drop	Resets field14 only in kind3 nodes; semantic meaning of field14 is not established.
func	func_020a391c	func_020a391c	drop	Writes raw file header byte3; pointer-valued context reaches its u8 operand, no proved header/enum meaning.
func	func_020a3250	func_020a3250	drop	Texture data setup/transfer preparation has unproved format/category/flag branches; no subtype label.
func	func_020a4d00	func_020a4d00	drop	Cell intersection predicate is referenced by drawing; exact standalone geometry contract is outside the fixed briefed partition.
```

## ui_locals_02_evidence.md

# UI scoped names02

The research proposes146 new primary declaration names across24 registered main C owners:36 parameters,32 locals,28 private typedefs and50 fields. Eleven directly linked named RecordDecl tags are separate from that primary count. The exact patch changes694 identifier tokens. It makes no source-file moves or global renames. All24 reviewed owners are productive;none was filled with cosmetic index/padding changes.

The current base is actual GATED29 at114f2c3d951d680d657fd9425b0fbd88f0131298,not the older561 discovery base. The initial immutable capture has8,096 files and verifies the complete7,711 production path/byte cohort equals the final UI02 source composition. Current registry2975/canonical2784/maps35/5,493 primary bindings are captured. UI02 whole-function/global25 names are reserved and unapplied;their independent review and any reason-only errata remain separate. The old whole-function/UI310 packets were never rewritten.

The new scoped cohort is explicitly151 models:the immutable UI02 base149,its additive sort finalizer,and the previously extra reused MI_CpuCopy8 assembly leaf. This newly scoped cohort has142 C models and nine registered assembly models. All143 earlier successful context briefs are reusable because actual source/include/tool/compiler-override bytes match;no fresh brief was needed. Old149/141 plus additive/UI copy receipts keep their original counts and chronology.

## Primary roles and limits

Declaration-specific selection derives from complete actual bodies,all captured callers/receivers,original ROM and physical record layouts. Whole-function proposed labels are reservation inputs,not semantic proof. ui_locals_02_semantics.json records every selected declaration type/offset/bound source-token context and its primary reason.

Registry access distinguishes the parentless prefix count from the reused total/output entry count. Actual order is pack parentless entries,save parentlessCount,append parented entries,sort only the prefix,then rebuild ordered output. The source control order stays exact. The228-byte registry access model does not acquire the unexplained final4 bytes of its232-byte configured interval.

InitRecord names an integer handlerAddress,the source initMessage and the observed releaseStorage/pooledRecord gates using actual Create/Release definitions. It still clears caller-supplied size,does not allocate,and copies only message words1/2. Raw one-bit truncation,all six physical operands and mismatched foreign declarations remain. Existing size,busy,id,parent,child,count,idx,loop indices,quotients and remaining arithmetic components stay unchanged.

Cursor and outVisitedNode are separate identities. Shared-index ancestor traversal,root omission and the original HideTree returned-cursor handler call are preserved. Attached does not promise successful insertion into a full parent/registry;RemoveChildEntry still does not clear the child link/flags. ReleaseStorage names a branch gate without a universal ownership/lifetime guarantee.

TransitionDuration/start-counter/state/coefficient/index names describe observed timer/sample roles without adding enum,unit,waveform,color or depth-bias policy. samplePosition can be elapsed or reversed before lookup;it is not always elapsed. Poll completion remains distinct from inactive return0. The unrelated/raw b8 field is retained because its consumer/policy contract remains unproved.

The original first148-binding/699-token draft and all24 actual successful compiler pairs are preserved in ui_locals_02_drafts/01_unproved_transition_active_flag. Two b8→transitionActive proposals were removed before freeze;only Begin/Poll were regenerated/replayed. Twenty-two identical owner receipts were retained. No historical run was relabeled. The final146/694 source pairs and component pins are immutable.

Private names with Access describe declared record views. The anonymous saved-counter/pool views remain8/12-byte access declarations at02130f4c;they do not widen that12-byte global owner into the neighboring64-byte scratch context. The separate complete64-byte global proposal is absent from the scoped patch. Saved render counters are named for actual+1/-100 bookkeeping,without geometric extrema or units.

Unknown flags,descriptor halfword components,bias policies,opaque header18e4,unknown backing/tail bytes and all foreign prototype placeholder names remain unchanged. Private helper/type names do not change layout or ownership. No type,qualifier,declaration order,expression,control,call,ABI,macro free capture or existing bug is repaired.

## Owner partition

| Owner | Parameters | Locals | Typedefs | Fields | Tokens |
|---|---:|---:|---:|---:|---:|

| func_020b1908 | 0 | 0 | 0 | 1 | 3 |

| func_020b1954 | 1 | 1 | 0 | 0 | 6 |

| func_020b199c | 1 | 1 | 1 | 3 | 24 |

| func_020b1a04 | 0 | 1 | 1 | 1 | 12 |

| func_020b1a70 | 2 | 1 | 1 | 2 | 20 |

| func_020b1a94 | 0 | 6 | 3 | 5 | 77 |

| func_020b1bc4 | 5 | 1 | 2 | 10 | 65 |

| func_020b1d90 | 2 | 1 | 1 | 0 | 31 |

| func_020b1e0c | 2 | 1 | 1 | 0 | 37 |

| func_020b1e98 | 1 | 0 | 1 | 1 | 13 |

| func_020b1ef4 | 2 | 0 | 1 | 0 | 19 |

| func_020b1f68 | 0 | 3 | 1 | 0 | 24 |

| func_020b204c | 1 | 2 | 0 | 0 | 11 |

| func_020b20b0 | 2 | 0 | 1 | 1 | 12 |

| func_020b20d0 | 2 | 0 | 1 | 1 | 27 |

| func_020b2148 | 2 | 2 | 3 | 8 | 113 |

| func_020b2380 | 1 | 4 | 3 | 6 | 66 |

| func_020b249c | 1 | 3 | 1 | 1 | 27 |

| func_020b24fc | 2 | 1 | 3 | 2 | 34 |

| func_020b2574 | 2 | 0 | 1 | 0 | 16 |

| func_020b2844 | 3 | 1 | 1 | 3 | 20 |

| func_020b286c | 2 | 1 | 1 | 1 | 15 |

| func_020b2910 | 1 | 1 | 0 | 2 | 11 |

| func_020b293c | 1 | 1 | 0 | 2 | 11 |


## Physical fields

Every selected field was resolved by exact declaration identity and owning record. This matters for Src.a versus the unused V3.a in ConfigureTransitionSlot. ARM layout rows are checked in their actual record blocks and preserve all offsets/bit ranges/types. Original complete envelopes and87 critical words are replayed.

| Owner/scope | Old → new | ARM position |
|---|---|---|

| func_020b1908/field:anonymous | p → objectPool | 4 |

| func_020b199c/field:G | a → objects | 0 |

| func_020b199c/field:G | b → orderedObjects | 112 |

| func_020b199c/field:G | n → objectCount | 224 |

| func_020b1a04/field:anonymous | e → objectPool | 4 |

| func_020b1a70/field:P | a → drawPriority | 4 |

| func_020b1a70/field:P | b → insertionIndex | 6 |

| func_020b1a94/field:Ent | f4 → parentAddress | 4 |

| func_020b1a94/field:Ent | f68 → drawPriority | 104 |

| func_020b1a94/field:Item | e → object | 0 |

| func_020b1a94/field:G | a → objects | 0 |

| func_020b1a94/field:G | b → orderedObjects | 112 |

| func_020b1bc4/field:O | f0 → handlerAddress | 0 |

| func_020b1bc4/field:O | f24 → elementStorage | 36 |

| func_020b1bc4/field:O | f48 → showTransitionEnabled | 72 |

| func_020b1bc4/field:O | f50 → hideTransitionEnabled | 80 |

| func_020b1bc4/field:O | f62 → transitionState | 98 |

| func_020b1bc4/field:O | f64 → xyScale | 100 |

| func_020b1bc4/field:O | f68 → drawPriority | 104 |

| func_020b1bc4/field:O | b1 → releaseStorage | 120:1-1 |

| func_020b1bc4/field:O | b2 → visible | 120:2-2 |

| func_020b1bc4/field:V3 | a → messageId | 0 |

| func_020b1e98/field:O | b1 → releaseStorage | 120:1-1 |

| func_020b20b0/field:O | b2 → visible | 120:2-2 |

| func_020b20d0/field:O | b0 → attached | 120:0-0 |

| func_020b2148/field:O | f58 → transitionDuration | 88 |

| func_020b2148/field:O | f5c → transitionStartCounter | 92 |

| func_020b2148/field:O | f60 → transitionCoefficient | 96 |

| func_020b2148/field:O | f62 → transitionState | 98 |

| func_020b2148/field:O | f63 → activeTransitionIndex | 99 |

| func_020b2148/field:O | b2 → visible | 120:2-2 |

| func_020b2148/field:Slot | f2 → duration | 2 |

| func_020b2148/field:V3 | a → messageId | 0 |

| func_020b2380/field:O | f58 → transitionDuration | 88 |

| func_020b2380/field:O | f5c → transitionStartCounter | 92 |

| func_020b2380/field:O | f60 → transitionCoefficient | 96 |

| func_020b2380/field:O | f62 → transitionState | 98 |

| func_020b2380/field:O | f63 → activeTransitionIndex | 99 |

| func_020b2380/field:V3 | a → messageId | 0 |

| func_020b249c/field:O | f68 → drawPriority | 104 |

| func_020b24fc/field:Slot | f2 → duration | 2 |

| func_020b24fc/field:Src | a → duration | 0 |

| func_020b2844/field:V3 | a → messageId | 0 |

| func_020b2844/field:V3 | b → eventCode | 4 |

| func_020b2844/field:V3 | c → eventValue | 8 |

| func_020b286c/field:O | f64 → xyScale | 100 |

| func_020b2910/field:anonymous | a → savedIncrementingRenderCounter | 0 |

| func_020b2910/field:anonymous | b → savedDecrementingRenderCounter | 8 |

| func_020b293c/field:anonymous | a → savedIncrementingRenderCounter | 0 |

| func_020b293c/field:anonymous | b → savedDecrementingRenderCounter | 8 |


## Mechanical, ABI and provenance proof

Fresh24 selected AST pairs preserve659 reference edges,32 calls and zero macro references. Complete declaration identities,reference targets,types,record layouts,statement/call order,control and literal values agree after declaration-specific inverse spelling. Expanded tokens and exact lexical reversal prove every other byte,including comments/whitespace/punctuation and macro definitions,unchanged.

Typedef/tag links are proved via ownedTagDecl and RecordType;only eleven named RecordDecl tags change along with their28 primary typedefs. Anonymous records stay anonymous. These are related tokens,not new primary declarations or recounted fields.

The fresh full151-model cohort includes24 selected pairs,118 freshly parsed unchanged C inputs and nine unchanged registered assembly sources. It preserves13148 reference edges,2219 calls and245 macro references. Original21 images,all9,945 module/kind/address/size/order symbol rows,151 complete text envelopes and203 selected qualified relocation equations are pinned.

Physical ABI quirks remain:legacy constructor register/stack operands;callback comparator8-byte entry addresses;raw-u8 bit truncation;the soft-float r1 scale input with mixed u32 caller declaration;and the zero-C-operand G3_LoadMtx44 call forwarding its predecessor physical r0 projection pointer through the literal LDR ip/BX ip adapter. No underdeclared operand,return,prototype,cast or raw arithmetic is repaired.

Fresh hypothetical scope146→reservedUI25 compatibility parses all142 C pairs and retains all nine assembly sources. Only the reserved25 global identifiers change;694 scoped token choices persist. The reservation uses original25 first-four-column tuples;whole-function reason corrections do not supply semantic evidence or change the scope contract. Nothing has been applied by this investigator.

Namespace validation screens all35 durable maps plus7469 current/archive TSV observations (337 unique contents),including pending/self copies and entire canonical history. Function owners/scopes normalize through the actual registry and reserved25 names. No prior accepted declaration identity is recounted or refined. Exact own-draft copies are classified separately from accepted maps. Portable source/header/directory/object namespaces and the hypothetical24 source moves pass.

Strict unified-hunk replay independently reconstructs every proposed file with no fuzzy/context relocation. Every actual current production path/byte equals the gated29 initial capture;registry and canonical records stay unchanged. Dynamic Python3.9 executable/resolved path/version/binary hash and actual Clang shim/version/flags are recorded in the initial/AST/validation receipts. No historical backend/version is inferred.

This is author-validated research pending independent approval. Root remains responsible for exact source application,native owner MATCH checks and the full ROM gate. No production/Git/native-build/config/docs/records mutations were performed here.

## ui_locals_02_report.md

# UI locals02

24 owners;146 primary identities (36 parameters,32 locals,28 private typedefs,50 fields),11 separately linked tags,and694 identifier edits. Exact initial gated29 capture and all original packets are preserved.

Fresh selected/full-cohort/future25 AST,ARM layouts,macro/token,original ROM,strict patch,namespace/history and no-recount checks pass. Initial148 draft remains archived;raw b8 is retained in final scope. No production edits or native builds. Independent approval remains required.

## ui_locals_02_independent_report.md

# UI scoped names02 independent review

PASS: approve the exact frozen original patch071de6ff and map11cfd3c6. All146 proposed primary bindings are individually supported across24 productive registered main C owners:36 parameters,32 locals,28 private typedefs and50 fields. No binding fixes or drops are requested. Eleven associated named RecordDecl tags are linked spelling companions, counted separately; total identifier edits remain694. No production source or global name was applied by this reviewer.

Every selected identity was re-resolved from its actual original declaration kind, byte offset, owning record/function and complete reference graph. The comparison includes all unselected declarations and references, not only changed spelling tokens. Fresh24 complete source pairs preserve659 reference edges,32 calls,1,313 typedef-reference edges,633 numeric layout rows and6,803 expanded tokens. Full declaration/member/call/control/capture/type graphs, canonical types, ownedTagDecl/RecordType targets, declaration order, literal values, operators, whitespace/comments/directives and exact lexical inverse agree. All694 expanded identifier edits match the bound declarations. No macro reference or macro spelling is changed. Implicit builtin RecordType targets for __va_list/__NSConstantString_tag are retained as exact builtin identities, not dropped.

Eleven named record tags are derived through each selected typedef's actual ownedTagDecl and RecordType edges. Their record ordinals and definition byte offsets are pinned independently. Anonymous records stay anonymous. The primary146 count excludes these tags and excludes any prior accepted binding. ConfigureTransitionSlot's Src.a duration field is distinguished from the unused V3.a declaration by actual field identity. Scope and types never rely on generic identifier replacement.

All10,613 frozen author inventory hashes/sizes and all enclosing/component pins pass. All8,096 initial raw files remain exact. Actual current7,711 source/header/config/sidecar/compiler/assembly/registry paths match the independent gated29 proof at114f2c3d. The strict unified patch reconstructs every final proposed byte in exactly24 sources, with zero path moves or other production changes. Both actual Python entrypoints resolve to the same Apple Python3.9.6 binary and produce identical complete component results; no redundant runtime repeat is needed. Compiler invocation shim, actual xcrun backend, version and seven include/tool/override hashes are observed dynamically. No author generator or validator was imported or executed.

The independent original-ROM comparison covers151 complete registered envelopes, all21 images, all9,945 module/kind/address/size/order bounds,203 qualified relocation equations (157 incoming,55 outgoing with shared edges),87 critical words and50 field-owner-specific ARM layout positions. The new scoped151 cohort is exactly the immutable global149 models, additive sort finalizer, and separately reused MI_CpuCopy8 assembly leaf:142 C/nine assembly. Global149/141 and later150/142 receipts retain their original counts. A fresh full151 pass plus142 scoped-to-future-alias pairs preserves13,148 references,2,219 calls and245 expression-begin macro edges; all nine assembly sources are unchanged.

Names were assessed from actual complete bodies, producers, receivers and original ARM, independently of proposed whole-function labels. Registry parentlessCount is the saved prefix count; entryCount is reused through packing/output. The actual parented append occurs before the prefix sort. insertionIndex describes temporary-entry insertion position, not object creation age. objectCount is an operational counter and does not guarantee accurate population for unvalidated zero/duplicate insertions. Parent/child/cursor/visited pointers preserve actual shared-state traversal, distinct return/output identities, ancestor ascent and final-root omission. childWindow is an adjacent-pointer view, not a UI window subtype.

releaseStorage and pooledRecord describe the actual Create/InitRecord/ReleaseRecord gates; embedded cleanup remains independent, borrowed record bytes are not universally freed, and no lifetime or successful-attachment guarantee is added. visible retains raw one-bit truncation. Transition duration/start counter/state/coefficient/index names describe actual threshold/sample use without new units, enum, waveform, color or bias policy. samplePosition may be elapsed or reversed before lookup. Both raw b8 fields remain unchanged because their complete consumer/policy role is unproved. scale/xyScale preserve float versus fixed32 representations, original signed half rounding and mixedu32/float caller declarations. Saved counters describe the actual+1/-100 render bookkeeping without monotonicity, coordinate or geometric-extrema promises.

All private Access types remain local record views. The228-byte registry view leaves the configured232-byte owner's4-byte tail unknown. Anonymous saved/pool access declarations at02130f4c do not own the neighboring64-byte context or the76-byte composite G view. The separate whole64-byte global approval belongs to the sealed UIExtra02 global packet and is not a scope edit. Unknown flags, payloads, descriptor components, numeric states, tails, missing operands/returns and existing bugs remain exact. In particular, zero-C-operand G3_LoadMtx44 still receives the predecessor's physicalr0 projection pointer through its actual LDRip/BXip adapter; no ABI/prototype repair occurs.

The real initial148-primary/699-token draft and227 artifacts include24 actual successful author compiler pairs. Only the two b8→transitionActive candidates were removed before freeze. Exactly22 proposed source copies are byte-identical to that draft; the other two differ only in five spellings restored to rawb8. This is an unpublished proposal correction, not a refinement/recount of prior accepted declarations. The two source phases, actual source hashes, linked-tag metric and dynamic compiler receipt must remain durable. All13 scoped leads remain verbatim; the global packet's15 leads and prior research-hold chronology are unchanged and separate.

All35 durable maps/5,493 primary rows remain exact and disjoint from the selected owners. Every one of7,469 frozen TSV observations (337 unique contents) is checked, separating global decisions, formal maps using both old/new header schemas, other inventories and exact own-draft copies. An identical same-proposal146 map or its archived148 stage is never an independent prior binding; unrelated maps remain checked. Canonical history/registry are unchanged:2,784 decisions/2,975 mappings; no new canonical or research-drop exception is introduced by this scope review.

Exact byte projection and all146 binding-map tuple identities commute with the separately approved reviewed25 global aliases. Applying scope first remains the required actual order. The hypothetical full7,711-path forward/inverse includes24 source moves, all non-name config fields and portable source/header/object/directory/casefold envelopes. It gives no approval to Unit or other pending packets. The global25 original/reviewed reason correction is independently sealed and never used as a substitute for declaration evidence.

The coordinator's exact frozen proposed-input check log contains24 MATCH lines and terminal exit0. This is a preapplication native result; source application and the final ROM gate remain coordinator work. Required durable copies and full reports/leads are pinned in ui_locals_02_independent_durable_requirements.json. The review performed no production, Git, native/full-build, config, documentation or record mutation.

## ui_locals_02_unresolved.tsv

```tsv
function_symbol	scope	old_identifier	reason
func_020b2148	field:O	b8	Retained raw flag:observed set/clear lacks complete consumer/policy proof;real initial proposal archived.
func_020b2380	field:O	b8	Same raw transition-related flag retained;do not claim general active-state contract.
func_020b1bc4	field:O	b3/b8	Aggregate bitfields cover multiple independent bits;no split,type,layout or policy names.
func_020b1bc4	field:O	f6a/f6b/f6c/f70/f74	Raw attributes/group/bias/bookkeeping fields have no additional complete semantic classification in this scoped partition.
func_020b2148	field:Slot	flag/f4/f6	Keep original one-bit policy flag and signed halfword components;no enum/unit/curve-label inference.
func_020b24fc	field:Src	b/c/f6	Descriptor payload halfwords and flag byte remain opaque even though copied exactly.
func_020b249c	field:O	b0..b8/unknown fields	Unused/unknown flag/header/layout declarations are not cosmetic naming targets.
func_020b2910	field:anonymous	pad	Interleaved pool-pointer word is untouched by this save function;retain original view spelling,type and offsets.
func_020b293c	field:anonymous	pad	Same untouched interleaved word;no padding/ownership expansion.
func_020b1908	field:anonymous	pad	Partial anonymous access view preserves raw preceding word;new objectPool field name does not rename the global.
func_020b1a94	global-access	data_02130fc8 tail	228-byte view leaves4 bytes of complete232 interval unexplained;no scoped/global widening.
func_020b2910	global-access	data_02130f4c/data_02130f58	12-byte saved-word/pool owner and separate64-byte context remain distinct;whole-global naming belongs to independent UI02 review.
func_020b18e4	support-only	opaque embedded header bit	Outside the24 scope owners;old held header/policy lead remains untouched.
```

## Unit actor proposals and review

The independent Unit erratum below governs the corrected vertex-color names and narrowed reasons. The original author reports remain verbatim.

## unit_extra_05_evidence.md

# UnitExtra05: 25 supported operations, eight retained gaps

This coherent family connects Unit actors, battle-slot footprints, animation resources and caches, command execution, palette updates and sprite instances. All 25 proposed aliases describe complete registered main ARM operations. There are zero data-global proposals and no quota-driven additions.

## Source and chronology

Initial physical source was561+exact approved UI310+reviewed UI41, rather than clean561. All7,711 production paths were independently reconstructed from the root baseline and those exact transforms;8,184 unique raw files were frozen. Committed/gated HEAD114f2c3d changed no physical source bytes. Registry2,975, canonical2,784,35 durable maps and5,493 prior primary identities remain the authority.

The mandatory chronology companion preserves the original20/25 tables, both reason narrowings, palette-versus-ID argument correction, exact historical self-copies and the getter-anchor distinction. The added world-coordinate getter is model165; the actor footprint search uses its Unit battle-slot coordinate getter. The two getters must remain distinct.

The mandatory reason-precision companion explicitly records the temporary resource override gates and zero-result fallback, and the binding-mode loader sentinel paths that can hide/clear/leave no current entry while returning1. The author TSV is unchanged; the independent reviewed reason table must carry those clarifications.

## Complete primary operation proofs

### func_02059018 → UnitActor_PreloadAnimation

Calls58fbc with the optional resource request cleared;58fbc forwards preload-only p4=1 to58bd8. The complete loader returns after cache/resource preparation before current-entry binding. Queue opcode3 and all other receiving callers use this to prepare an animation before later execution. No allocation-reservation guarantee is added.

Actual complete anchors: func_02058fbc, func_02058bd8, func_020585b4, UnitActor_ProcessCommandQueue, SpriteAnim_Create.

### func_0205902c → UnitActor_LoadAnimation

Runs the complete loader with preload-only p4=0, preserving readiness failure. Ordinary ready entries are bound/attached, but underlying policy/sentinel paths can return1 without a new binding: the policy guard can leave state as-is, animation0xff hides the current animation flag, and resource0xffff clears current entry. On nonzero return this wrapper restores prior palette-update enablement and retains all original unit-dependent and actor-flag postprocessing. No successful-bind guarantee or ABI/prototype repair is introduced.

Actual complete anchors: func_02058bd8, func_020585b4, func_0205f014, SpriteAnim_Create, func_0206606c, func_0205eb34.

### func_02059af4 → UnitActor_QueueAnimationCacheCleanup

Calls its insertion callback with manager and actor, writes command kind2/direction/flags1/animationId. QueueAnimation orders this cleanup after its kind0 animation request for both insertion policies. The complete kind2 receiver first attempts cache pruning; if a different nonnull current key prevents that, it waits or attempts animation switching and retries. A null current entry is allowed to complete cleanup. It is distinct from the existing kind0 constructor.

Actual complete anchors: UnitActor_QueueAnimation, UnitActor_ProcessCommandQueue, func_0205d21c, func_0205f014, UnitActor_QueueAnimationCommand.

### func_0205ba54 → UnitActor_UpdatePaletteOverride

Uses the actor's palette buffer+0xe4 and recorded byte count+0xec. Enabled updates bind that buffer override; disabled updates submit the actor unit/buffer/count to d399c. That complete receiver either refreshes the palette group under its existing global state or stores the request for later handling, so the alias does not promise immediate drawing.

Actual complete anchors: UnitActor_ArePaletteUpdatesEnabled, UnitActor_BindPaletteOverride, UnitActor_PreparePaletteBuffer, func_020d399c, UnitActor_ProcessCommandQueue.

### func_0205cce4 → UnitActor_SyncTilePlacement

Actual slot-coordinate getters2e/2f supply tile x/y. Map_TileToWorldPosition writes x=32*tileX+16, height=16*cellHeight, z=32*tileY+16. Existing map flags modify height; actor flag4 follows the existing map/policy predicate except when its override is active. Unit flag0xb can set actor0x100 without an else clear. The reverse helper5cca8 writes world x/z divided by32 back into slot bytes8/9 before resynchronizing. No unknown category or coordinate-unit label is introduced.

Actual complete anchors: Unit_GetBattleSlotProperty, UnitActor_GetOrCreate, func_0205cca8, func_02090384, Map_TileToWorldPosition, func_02065fcc.

### func_0205d21c → UnitActor_PruneAnimationCaches

Resolves the resource ID and rejects only a nonnull current node with a different packed animation/resource key. Looks first in cache+0x7c by animation ID, otherwise cache+0x78 by packed key. If found, temporarily removes that node, calls exactly that list's pruner and prepends the retained node. The pruner may decline when another current node remains in the list. Neither a null current entry nor failed lookups force failure; returns1 in both cases. The alias makes no whole-list or unique-cache-category guarantee.

Actual complete anchors: func_02062378, func_0205d178, func_0205d0d4, List_FindByKey, List_Remove, List_Prepend, UnitActor_ProcessCommandQueue, func_0206e60c.

### func_0205d2f4 → Unit_FootprintContainsTile

Calls the complete footprint emitter with unit and supplied origin, then compares both query bytes against each emitted coordinate. Actual ROM consumed table windows are the8 neighbor pairs at02119c7a,5 pairs at02119c8a and2 pairs at02119c94, each added to the origin along with the origin itself. Original numeric unit predicates choose9/6/3/1 tiles; those categories remain unnamed. Query y is the fifth incoming stack operand. Byte wrapping and supplied-origin behavior remain exact.

Actual complete anchors: func_0205d368, func_0205d4f8, func_0205d6ec, func_020663d0, func_020c0934, func_020c7f58.

### func_0205d4f8 → UnitActor_FindAtTile

Walks the manager actor list at+0x25a0, retrieves the Unit battle-slot coordinates through UnitActor_GetBattleSlotPosition and the attached unit, and returns the first actor whose generated unit footprint contains the queried tile. The receiving FindUnitAtTile wrapper extracts the unit from this actor result. This is distinct from the separately audited GetTilePosition getter, which divides actor world x/z by32; the search uses slot coordinates.

Actual complete anchors: UnitActor_GetOrCreate, UnitActor_GetBattleSlotPosition, UnitActor_GetUnit, func_0205d2f4, UnitActor_FindUnitAtTile.

### func_0205d6ec → Battle_FindUnitCoveringTile

Scans exactly18 pointers from the battle-unit table. For each nonnull unit, optionally requires the inverse of safe flag1, reads its slot-coordinate bytes8/9 and returns the first footprint match. One caller requests that exclusion; movement occupancy passes0. This closes the old noncanonical footprint-search lead while removing its unproved 'live' label; no alive/dead meaning is asserted.

Actual complete anchors: Battle_GetUnitTable, Unit_GetProperty, func_02061d90, func_0205d2f4, Unit_FindAtTile, func_0205cb4c.

### func_0205ed58 → UnitActor_RebuildPaletteBuffer

Every path copies the recorded byte count from palette source+0xe8 to mutable buffer+0xe4. Selected existing manager/actor policies additionally clear actor0x200 and invoke tint rebuilding with0 or31. No unknown tint-policy enum, balanced notification or immediate binding guarantee is introduced.

Actual complete anchors: UnitActor_PreparePaletteBuffer, func_0205def4, func_0205ef58, func_02064420.

### func_0205f014 → UnitActor_SwitchAnimation

Complete execution helper resolves default direction, handles no-current/no-animation sentinels, loads or hides animation entries, checks direction compatibility, applies direction, resets frame and preserves pause/readiness policies. Queue execution and the complete movement/facing receivers retry until its result is nonzero. Name describes the full animation switch operation without guessing the caller's numeric policy values.

Actual complete anchors: func_0205902c, func_02065dfc, func_02065e5c, SpriteAnim_SetFrame, UnitActor_ProcessCommandQueue, func_0205f450, func_020650c8.

### func_020622f8 → Unit_ResolveSpriteResource

The temporary status-bit11 path requires both !(Unit_GetProperty(unit,8)&0x20) and nonzero caller x. It copies12 bytes of property0x27, temporarily sets bit11 and scans for the first nonzero resource override. Only a nonzero override returns early; zero overrides and either skipped gate fall back to02058110 using base unit-data properties53/55. Actual SpriteAnim construction stores the resource ID at+0x148. C void declaration remains: both the early epilogue and fallback callee epilogue forward physical r0.

Actual complete anchors: Unit_GetProperty, func_02048f1c, func_02058110, func_020623ac, SpriteAnim_Create.

### func_02062378 → UnitActor_ResolveAnimationResource

Extracts actor0x100, retrieves its Unit and passes animation ID, caller policy and the extracted policy to623ac. Loading packs the result with animation ID and SpriteAnim_Create stores it at resource+0x148 separately from animation+0x14a. Layer visibility and cache-pruning consumers use that same resource key. Source void declaration and physical-r0 forwarding are preserved.

Actual complete anchors: UnitActor_GetUnit, func_020623ac, func_020585b4, UnitActor_SetAnimationLayerVisible, func_0205d21c, SpriteAnim_Create.

### func_020623ac → Unit_ResolveAnimationResource

If caller policy is clear or the animation-membership predicate succeeds, forwards622f8 with the supplied fourth policy; otherwise calls62270. That alternate resolver scans the same status resource overrides before falling back to unit-data properties54/56. The membership scan matches metadata+4 animation IDs below0xff across73 rows; no semantic class is inferred from the membership. Both terminal BL/POP sequences forward physical r0 despite void source.

Actual complete anchors: func_020622f8, func_02062270, func_02058200, func_02048e3c, func_02062378, SpriteAnim_Create.

### func_02063e1c → UnitActor_SetAnimationFrame

A nonnull actor current entry supplies its animation pointer to SpriteAnim_SetFrame. Original ARM changes only r0 during the guard and pointer loads, leaving incoming r1 as the frame operand. All receiving callers' actual register setup is retained. The C owner and callee declarations intentionally omit this parameter; no prototype repair or forwarding expression is introduced.

Actual complete anchors: SpriteAnim_SetFrame, UnitActor_ProcessCommandQueue, func_020594dc, func_02059544, func_02059e2c, func_0206411c.

### func_0206411c → UnitActor_QueueStateAnimationTransition

The state-animation resolver scans active Unit status bits for metadata+4 animation IDs, preserving its raw special cases. This operation either resets the paused current animation, queues a kind4 restart, or derives control flags and queues kind16 plus kind2 cleanup. The fourth input selects current versus derived ID in cleanup. These are proved sequence roles, not named unknown policy values.

Actual complete anchors: func_020623ec, func_02048e9c, func_020624c8, func_02063e1c, UnitActor_EnqueueCommand, UnitActor_ProcessCommandQueue, func_02064080, func_020660f4.

### func_020642a0 → UnitActor_QueueStateAnimation

Forwards manager, actor and caller policy to the complete state-animation sequencer with its fourth current-ID-restoration policy cleared. Actual direct callers include actor creation, movement completion and a script request whose complete body waits for the Unit actor command queue.

Actual complete anchors: func_0206411c, UnitActor_QueueStateAnimationByUnit, BattleScriptNative_QueueUnitActorStateAnimation, UnitActor_GetOrCreate, func_020616cc, func_02068d68.

### func_02064420 → UnitActor_ApplyAnimationControlFlags

Interprets command mask4 as looping,2 as pause and0x40 as forced layer palettes through complete receivers; preserves two opaque control calls at0x400/0x200. Bit0x800 can rederive/rebuild palette state; bits8/0x10/0x20 map to actor draw flags0x200000/0x400000/0x800000. No names are assigned to the opaque controls or policy values.

Actual complete anchors: UnitActorManager_SetAnimationLooping, UnitActorManager_SetAnimationPaused, UnitActor_ForceLayerPalettes, func_0205934c, func_02059428, func_0205ef90, func_0205ed58, UnitActor_ProcessCommandQueue.

### func_02065dfc → UnitActor_IsAnimationDirectionCompatible

Uses original incoming r0 as the actor in an underdeclared UnitActor_GetUnit call. Accepts three existing numeric Unit predicates unconditionally; otherwise compares animation byte0x143 with requested direction. SpriteAnim_SetDirection selects its layer bank with direction&1 and stores the complete direction byte at0x143, proving compatibility rather than a resource-ID category.

Actual complete anchors: UnitActor_GetUnit, func_02065ea8, func_02065d94, func_02065fb4, SpriteAnim_SetDirection, func_0205f014.

### func_02065e5c → UnitActor_ApplyAnimationDirection

Uses incoming r0 for the omitted UnitActor_GetUnit operand. Preserves an opaque predicate and discarded direction-property call, applies SpriteAnim_SetDirection to the supplied cache node's animation and optionally stores the logical direction byte0x142. It does not rename any numeric Unit group or repair the discarded result.

Actual complete anchors: UnitActor_GetUnit, func_0206558c, Unit_GetBattleSlotProperty, SpriteAnim_SetDirection, func_0205848c, func_020585b4, func_0205f014.

### func_02059798 → UnitActor_UpdateInstanceTileGrayscale

The actual position updater calls positionCallback(instance,callbackData); this callback ignores the second operand, divides instance world x/z by32, truncates to tile bytes and updates instance draw flag0x2000000 from tile bit0x2000. SpriteAnim_Draw forwards that precise instance flag; SpriteAnimLayer_Draw writes all three RGB fields from the same low5-bit component when it is set, proving grayscale. The original single-argument callback declaration and return0 stay exact.

Actual complete anchors: func_02090298, func_02059a48, SpriteInstance_UpdateProjectedPosition, SpriteAnim_Draw, SpriteAnimLayer_Draw.

### func_02059a48 → UnitActor_SetTileGrayscaleUpdatesEnabled

Actor-owned SpriteInstance begins at actor+0x1c. Actor+0x68/+0x6c are instance callback+0x4c/data+0x50. Enable installs the grayscale updater with actor callbackData; disable nulls the callback and clears instance grayscale. Both paths write-1 to instance previous-world x/y/z at0x1a/0x1c/0x1e, forcing the real projection updater to re-evaluate changed placement. The callback data is not cleared on disable.

Actual complete anchors: UnitActor_GetOrCreate, func_02059a8c, SpriteInstance_Init, SpriteInstance_UpdateProjectedPosition, func_02059798.

### func_020624c8 → UnitActor_GetAnimationIdOrNone

Reads animation ID+0x14a from the actor current entry, with0xff for absent entry. SpriteAnim_Create separately writes resource ID+0x148 and animation ID+0x14a from the actual creation arguments. The previously named getter has the same nonnull read but returns0 when absent. The new alias preserves the deliberate no-animation sentinel and all caller comparisons; it is not a second alias for the existing getter.

Actual complete anchors: SpriteAnim_Create, UnitActor_GetAnimationId, UnitActor_ProcessCommandQueue, func_0206411c, func_0206e60c.

### func_020596ac → UnitActor_IsPolygonIdInUse

Checks actor+0x64, which is its base instance+0x48, except actors excluded by the unchanged Unit raw0x20 policy; additionally checks all five projection instances of stride0x54 at instance+0x48. The actual draw chain sends this value as layer p2, then ov000 a5 to the polygon-attribute word bits24+. Layer p1 instead is paletteAddress and goes through record+0x30 to the palette-base word; these operands are explicitly distinguished. Final command-template and direct-register receipts establish the ID bit role. It tests use only within these manager-owned records.

Actual complete anchors: UnitActor_GetOrCreate, SpriteInstance_InitForProjection, SpriteAnim_Draw, SpriteAnimLayer_Draw, func_ov000_01ffb8bc, func_ov000_01ffaf78, MapCursor_DrawTexture.

### func_0205975c → UnitActor_ChoosePolygonId

Queries the actual manager polygon-ID-use predicate for each ID5 through20 and returns the first unused value. If all are used, returns5 anyway. Actual actor creation stores this value in base or projected instance polygon-ID fields. The helper writes no reservation/allocation state and does not guarantee uniqueness; Choose describes that bounded policy including collision-prone fallback.

Actual complete anchors: func_020596ac, UnitActor_GetOrCreate, SpriteAnim_Draw, func_ov000_01ffb8bc, func_ov000_01ffaf78, MapCursor_DrawTexture.

## ABI, original ROM and identifier-only mechanics

All165 actual complete models have terminal root briefs:149 initial, then8+2+2+2+1, plus the final getter. Complete sources, receiving callers, operative definitions and original module-qualified envelopes were inspected. The two registered assembly models remain assembly.

The final ARM replay covers 163 C AST/layout/token pairs, 2 unchanged registered ASM, 12,559 declaration/member reference edges, 1,871 calls and 226 hypothetical identifier edits.
Full declaration/reference/type/control/call/order graphs, record layouts, macro definitions/captures and expanded token kind/spelling/flags/order agree after exact alias reversal. Every original type, prototype, expression, literal, string, order and control path is retained. The earlier164 analysis records are reused only under exact input/header/compiler/backend/flags/runtime hashes; one getter pair is additive.

Resource resolvers retain void-source physical-r0 forwarding. The frame adapter retains omitted incoming r1; direction adapters retain omitted GetUnit r0 and discarded calls. Dynamic insertion, original direction stack operand, instance callback ABI and disable quirks remain exact. Every original selected signature is listed in ABI_proofs.json.

Original-ROM evidence checks all21 images/all9,945 all-kind bounds, 5,466 unique physical relocations and45 critical ARM words.
The actual template producer writes0x002b2a29/default0x001f00c0. Layerp2→ov000a5 supplies polygon bits24+ in command+4; layerp1 is paletteAddress→record+30→command+0xc. Direct0x040004a4/a8/ac register writes match the ordered header and payload packing. Footprint tables are proved only as consumed signed-offset windows, without any new whole-global ownership claim.

The polygon-ID chooser tests5..20 then returns5 even if all are used; it neither reserves nor guarantees uniqueness. Pruning allows a null current entry, touches only the matched cache list when permitted, and returns1 when both lookups miss. The actor footprint query uses battle-slot coordinates. Unknown Unit categories/flags, resource policies, paired status relations and tails remain opaque.

## Exact historical leads and held limits

Three exact noncanonical rows remain preserved with file/row hashes: the old footprint-search lead, resource predicate lead and ScriptExtra05 kind2 lead. New separate neutral closure resolves only footprint search and cleanup. The old live label is not inherited: flag1 has no proved alive/dead meaning. Resource membership remains held. Formal drops02065d94/02065fb4 are context-only and unrenamed. Earlier Unit04 tenholds and Unit03 retained leads remain unchanged.

Eight retained gaps have concrete next leads in unresolved.tsv: resource-ID membership, extra preload policy, two cache policies, inverted flag1, paired-status cleanup, broader reference cleanup and the property45 byte category.

## Validation boundary

Only read-only ARM Clang analysis and original-ROM disassembly were used. No production compilation, full build, Git operation, source/config/docs/records mutation or runtime action was performed by this investigator. Actual Python3.9.6 executable/version/hash, compiler/backend and binutils provenance are recorded. Root native checking passed original25 and combined50; the final reason-only25 keeps every first-four tuple and does not imply semantic approval. Root owns independent review, application, owner MATCH checks and the full-ROM gate.

## unit_extra_05_report.md

# UnitExtra05 author validation

PASS:25 proposed function names, zero globals, eight retained gaps from33 candidates. All165 actual registered models and all165 root briefs are captured. ARM checks pass163 C pairs/two unchanged ASM,12,559 references/1,871 calls/226 identifier edits. Original ROM:21 images/9,945 bounds/5,466 physical refs/45 critical words. All7,711 current paths and bytes equal the exact initial checkpoint29 composition.

Final TSVc2c4e316 preserves all first-four tuples from native-checked66f938db. The original20/25 drafts, both known self-copies, two reason narrowings, palette-versus-ID argument correction and battle-slot/world-getter distinction are mandatory chronology. The two independent reason precision clarifications must accompany the reviewed table. Unknown categories/flags/policies/tails and eight concrete leads remain opaque.

No production writes, Git, production compiles or builds. Independent review/application/full gate remain root-owned.

## unit_extra_05_unresolved.tsv

```tsv
symbol	status	observed_contract	next_primary_lead
func_02040740	HELD_RESOURCE_MEMBERSHIP	Returns true exactly for resource IDs0x8f and0x91..0x98; all consumers prove flip handling and related direction exceptions, but no record/resource identity justifies a semantic category name.	Preserve render_extra_01 exact old lead; inspect actual sprite resource index records and their animation/layer consumers for all listed IDs without inferring species from membership.
func_02058fbc	HELD_EXTRA_PRELOAD_POLICY	Complete loader proves preload-only operation; this wrapper forwards an extra second-resource request that the simpler02059018 clears. The policy is not yet independently classified enough for a distinct useful alias.	Trace every0206e74c caller policy and the request/cache ownership in02058bd8/020585b4; do not invent resource-bank classes.
func_0205d0d4	HELD_CACHE_LIST_POLICY	Prunes and releases actor cache head+0x78 only when current entry+0x74 is not in that list, with extra projected-instance cleanup; the distinct cache class is unproved.	Trace resource-request policy and attached-instance membership through020585b4/02058ba4/02058bd8 across all resource metadata kinds.
func_0205d178	HELD_CACHE_LIST_POLICY	Prunes and releases actor cache head+0x7c only when current entry+0x74 is not in that list; the distinct cache class is unproved.	Compare all producers and reference counts of cache heads+0x78 and+0x7c without treating the offset or numeric mode as a domain.
func_02061d90	HELD_FLAG_DOMAIN	Exactly inverts safe unit flag1; optional footprint-query exclusion and traversal constraints do not establish an alive/dead label.	Find complete flag1 setters/clearers and original status metadata/text consumers before naming its domain.
func_02061da8	HELD_PAIRED_STATUS_DOMAIN	Clears linked-unit slot reference/status bits under flags0x19 and0x20 and recursively follows the other direction; exact partner relation semantics remain unknown.	Trace flag0x19/0x20 producers, battle-slot+0x23 reference assignment and status records through effect execution and script commands.
func_02061ec0	HELD_REFERENCE_CLEANUP_DOMAIN	Calls paired-status cleanup, clears two own references and flags0x3b/0x35, and clears incoming battle references across18 units. Exact broader relationship/status contract remains unproved.	Trace each reference producer0205d878/0205d8f0 and flags0x3b/0x35 alongside Unit_RemoveFromBattle and script opcode0x6a7; preserve partial-cleanup behavior.
func_02062208	HELD_UNIT_POLICY_BYTE	Tests byte1 of unit battle-slot property0x45 against2; resource/placement/height callers do not prove the numeric category name.	Trace complete property0x45 producer and actual metadata definitions; keep the policy value opaque until its gameplay/rendering identity is proved.
```

## unit_extra_05_independent_report.md

# UnitExtra05 independent review

PASS for the exact reviewed25 table. Twenty-three original names are supported;two are corrected to precise vertex-color names. Four reasons are narrowed. No names are dropped and no additional candidates are introduced. The original author packet remains immutable.

All10,588 frozen entries,8,188 initial observations/8,184 unique raw paths,and the complete7,711-path current source bridge pass. The four repeated observation paths carry identical hashes. Current source is frozen114 plus approved UI146,whose24 owners have zero intersection with the165 Unit models. The current36th prepared durable map is the exact approved UI146 map;the author baseline35/5,493 is preserved separately from current36/5,639.

Fresh independent163 C AST/layout/expanded-token pairs plus two unchanged assembly sources preserve12,559 references,1,871 calls,317 macro references and226 identifier edits. All types/qualifiers/layout/order/control/calls/literals/macros and lexical inverse agree. All165 registered original envelopes,5,466 qualified physical references,120 selected incoming/119 outgoing records,45 critical original words,21 original images and9,945 all-kind rows pass. Three existing ambiguous modifiers are preserved;only ov001/ov016/ov017 have zero symbol rows. No author validator was imported or executed.

Actual whole bodies and receiver/producers establish animation preloading/binding/sentinel semantics,command kind2 cleanup/retry behavior,conditional palette copying/binding,footprint/battle-slot coordinate paths,physical r0 void results and omitted r1 frame forwarding. Numeric unit/state/direction/flag/footprint policies remain opaque. Polygon ID is established through p2→ov000a5→polygon payload bits24+,with paletteAddress p1 traced separately. The chooser does not reserve or guarantee unique IDs. Vertex-color mode says nothing about textured-pixel desaturation.

Full canonical history including all drops,registry,current/archive queues and the declaration-map namespace pass with no global conflict or canonical-drop reopening. Historical noncanonical live-unit/cache-follow-up leads remain exact and close only through the narrower primary contracts. Portable source/header/directory/object namespaces pass for the combined49 moves/50 names. Root's revised50 native input is pair-exact and reports50 valid/0 refused.

Required durable companions: retain the full original author report/evidence and eight held rows;all five author mandatory chronology/prior-lead/reason companion JSON files;both preserved original20/25 snapshots and their self-observation failure history;this full independent report/proofs/verdict and both mandatory erratum files. Place the independent erratum prominently before historical grayscale wording. Append/apply only the reviewed table with the two corrected vertex-color names. Root still owns postapplication source/tree checks,selftests and the full original-ROM gate.

No production,Git,config,docs or native-build mutation occurred in this review. Dynamic Python3.9 executable/resolved path/version and actual Clang inputs are pinned.

## unit_extra_05_independent_erratum.md

# Mandatory UnitExtra05 independent erratum

Use `unit_extra_05_independent_reviewed.tsv` for acceptance/application. The author original25 table and every original author artifact remain unchanged.

Two names are explicitly corrected: `UnitActor_UpdateInstanceTileGrayscale` → `UnitActor_UpdateInstanceTileVertexColorMode` (02059798),and `UnitActor_SetTileGrayscaleUpdatesEnabled` → `UnitActor_SetTileVertexColorUpdatesEnabled` (02059a48). Actual callback flag propagation into SpriteAnim_Draw/SpriteAnimLayer_Draw establishes equal RGB **vertex-color** packing. It does not prove that colored texture pixels become grayscale. Every broader grayscale-rendering claim in the historical author prose is superseded by this distinction. The mode/flag/source behavior is unchanged.

Four reason rows are corrected:5902c binding-mode loader can succeed on sentinel hide/clear/no-current paths;622f8 override requires both raw0x20-clear and nonzero caller input and zero override falls back;59798 describes the vertex-color operation;59a48 writes callbackData only on enable and preserves its existing word on disable,including first-time disable. No source,ABI,type,flag,field or control repair is proposed.

All25 kind/old/action/order values remain unchanged;exactly two name columns and four reason columns differ. Full original/reviewed rows and both hashes are in the additive JSON companion. The original20 b7f5 and original25 66f9 snapshots,their narrowing/error-classification chronology,and all eight held rows must remain preserved. No canonical historical drop is reopened.

Original TSV SHA256: `c2c4e3169049b1b36fe9ed518bad5113b3089da68556e9f6110aa67455efbeaa`. Reviewed TSV SHA256: `cebcc14cf782b16295e14f1f886298b81a970e7a9f77e6c02e47e91029ca24e8`.

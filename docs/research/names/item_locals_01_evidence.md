# Item-info scoped naming pass 01

Read-only proposal against exact current anonymous main C owners at **0d6e10ab**, before the frozen Sound03+Game04 global89 substitutions. **28 productive owners,84 declaration bindings,241 identifier-token edits,0 no-ops.** Only research artifacts, immutable base copies and proposed copies were written. No production edits, Git mutations, compiler code generation or builds occurred. Clang syntax/AST/layout inspection and patch dry-run are read-only. Root must apply this scope against its exact base hashes before applying the89 global renames; the manifest/token audit also record each pending ItemInfo function name for later namespace composition.

## Corrected discovery identity and scope

Game04 TSV SHA256 is c5f03d8948e4933703dd74b9918527d840b153b7ca9a78cfc57dda1567b6e99f. The corrected independent review accepts35 function owners and4 globals, with unchanged namepairs and explicit corrections for21 stat-tilemap pointers, owned ability buffers and the mixed cached-u16 text completion input. This scope uses that corrected evidence, not an earlier interpretation. All28 selected current sources equal their exact Game04 immutable discovery snapshots; no reconciliation or namespace inference is needed at this pre-global stage.

All17 prior scoped maps were normalized through the current registry and are disjoint. Every selected main C owner has one complete registered .text range whose address/size/ARM mode matches the actual original ROM symbol. Assembly-selected stale drafts are excluded. The two large draw aggregators02110504/02111ad4 are read-only models; five helpers have no productive bindings and are excluded:02111394,02111788,02111a24,021120f4,021121b4. No Sound03 owner is scoped.

The owner types remain partial views exactly as written. All padding, helper type names, pointer/integer views, signedness, external declarations, array bounds, pragmas, expressions, statement order and control flow are unchanged. Global variable and function identifiers remain their current originals; pending global names are not applied by this proposal. Proved fields inside anonymous extern records are scoped through their actual Clang field declaration IDs, not through global word replacement.

## Tasks, selected unit/item and pages

The two view tasks set viewKind and taskActive, load/setup graphics, consume redraw requests, yield through task+0xc and clear active after shutdownRequested. Their actual callbacks are installed by Task_Create. Only the task parameter, yieldCallback field and proved state fields are named. Numeric view codes, refresh precedence and existing missing-prototype arguments are retained. Stop functions request shutdown and release resources; their names do not imply synchronous joining.

StopUnitView reuses one local for three owned ResourceHeap4 allocations at owner+0x24/+0x10/+0x18; it becomes ownedBuffer. Those individual fields remain anonymous rather than inventing distinctions between ability-detail/list buffers. The separate inline stat-comparison block is not confused with those allocations.

SetUnit names its original u32 parameter unit and the actual selectedUnit word consumed by Unit_GetProperty/stat helpers. SetItem/SetComparisonItem and GetItem name the selected u16 itemId without changing refresh-on-change or comparison mode logic. ShowEquipment names equipmentSlot while preserving the original u32 parameter, `(s32)` comparison, byte narrowing and negative sentinel. No unsigned-clamp repair occurs.

Ability category roles are established by the actual ability-list builder/renderers and forwarded setter. Category codes remain numeric and unclassified. Next/Previous page helpers name pageIndex/pageCount/textRedrawRequested and the separate detailView/transitionState fields; the original view4/state2/pageCount>1 guards, wrapping, byte widths and sound8 are unchanged. No category-specific gameplay labels are introduced.

## Equipment-stat comparison

PreviewEquipmentStats receives an equipment-array address, established by020b9d28 and overlay011 callers copying/substituting five equipped-item u16 values. The parameter becomes equipment but stays the original u32, with its original extern prototype and argument order. No pointer/ABI repair or HP/MP/stat label is introduced.

SetComparisonStats copies eight u16 values through four existing Pt pairs. Pt's a/b fields become firstValue/secondValue, as do the paired temporaries; parameter stats, destination comparisonStats and pairCount describe this copy only. The helper type remains Pt and the global view remains Pt[4]. Original pointer increments, decrement/order, numeric comparison mode3 and unconditional refresh remain exact.

## Shared graphics ownership

The shared payload word at owner+0xc is transferred out of request02132abc+0x18, whose pointer is cleared by PollSharedGraphicsLoad. Actual load/poll/free consumers prove sharedGraphicsData. The active word+0x9c spans request/payload ownership and remains set after successful polling, so it becomes sharedGraphicsActive rather than loadingInProgress. Begin's existing payload-present early return, both request clears, request flags and resource IDs stay unchanged. Descriptor indices, request-option bits and unproved fields remain anonymous.

Poll retains the two requests' short-circuit order, transfer/clear and return values without clearing active. Release clears active, releases both requests, frees payload and clears the word in the same order. GetSharedGraphicsData retains the original u32 result. No payload struct, texture address, pointer type or allocation behavior is invented.

## Mixed text-completion behavior and hidden ABI

AreTextTransfersComplete tests the word at0211e880, the u16 at owner+0x96 and ten detail-panel handle words. The cached u16 is **cachedTextValue**, not textHandle. Unit_GetProperty(unit,0xc) writes it in0210f920,0210f9ec clears it, and the completion query forwards it to02057354. Its u16 type, promotion, `(u32)cachedTextValue != -1` expression and all existing behavior are preserved. No claim is made that the value is always a handle, that this is a bug, or that every retained text window is checked.

The first full-word query input becomes textObjectId in its own actual extern-record view; local panelIndex names the ten-entry loop. Other unused fields and original global aliases remain unchanged. UpdateItemName names only itemId; unresolved position-layout fields remain anonymous.

The original halfword load at021119bc is e1d009b6. The original02057354 draft has no written input parameter, yet its call at02057358 forwards incoming r0 unchanged to Obj_FindById02053150 before checking GraphicsTransferQueue. That primary ABI proof is rechecked without changing any signature. The excluded menu-idle wrapper021121b4 remains its original LDR/BX tail forwarding to02101b84, including the hidden returned r0; this scope does not rewrite it as a declared BOOL function.

## Detail-panel state and exact stat-pointer count

The request/updater pair establishes detailView, nextDetailView, transitionState, signed scrollPosition/scrollTarget/scrollStep. Getters, IsDetailTransitioning and RequestDetailView name those roles only. Numeric transition values0..4, the original unsigned range expression, specialized-view raw-array deferral, selector3 raw unit clear, redraw stores, narrow types and scroll constants are retained. Unused +0xe and helper A fields/padding stay anonymous. These are distinct from menu-transition idle, shared setup ready and view taskActive; their getters retain original signed/unsigned types.

The stat-tilemap interior view is exactly **21 pointers,84 bytes**, starting owner+0x40 at02132674 and ending exclusively owner+0x94 at021326c8. Setup derives one from current BG2 and20 from loaded stat tilemaps; release iterates all21. Original comparisons at0210e8d8 and0210e9f4 are independently verified as immediate21. This scope does not add/resize/rename an array in any partial owner padding, or absorb the cached text values beginning+0x94. The21-pointer evidence is a model constraint, separate from this proposal's84 declaration-binding count.

## Mechanical verification and artifacts

`item_locals_01_generate.py` selects exact parameter/local/field declarations using ARMv5TE Clang IDs. Complete pre/post reference graphs, declaration kinds/types/order and transformed selected target identities match, including unchanged extern/global references and anonymous extern record fields. Helper type and global/function identifiers are untouched. All28 owners have no selected macro definitions, expansions or spelling edits.

An independent lexer verifies only241 complete identifier tokens changed; whitespace, comments, literals, bounds, operators, casts, pragmas and control-flow tokens remain identical. Exact descending-offset reversal reproduces each immutable base byte string. `item_locals_01_extra_verify.py` compares actual complete ARM record layouts for all28 base/proposed pairs: offsets, nested-record depth, bitfield offsets, sizeof and alignment signatures match. AST exact types/order and unchanged nonidentifier layout tokens independently preserve every partial view.

`item_locals_01_verify.py` independently reconstructs every patch hunk, checks all28 immutable base/proposed SHA256 pairs and runs patch --dry-run with no offsets or rejects. All28 current production owner hashes still equal their original bases. The original extracted ARM9 equals build/arm9.bin with SHA25635c0a8507eb0ec8fc8b0b91796fe5ace0f49fc6a743d8d355060ad0138434330. All213 Game04 contained relocation words and the108 within selected owners are rechecked against original bytes and decoded targets. Corrected21-pointer comparisons, cached-u16 load, hidden-r0 query forwarding and excluded return thunk are recorded in item_locals_01_rom_proof.json.

Review inputs under naming-pass1: item_locals_01.patch, _map.tsv, _base_hashes.tsv, _manifest.json, _token_audit.json, _rom_proof.json, _evidence_hashes.json, _plans.py, _base/src/main and _proposed/src/main. Generators/verifiers are research-only. No production patch or global rename was applied here.

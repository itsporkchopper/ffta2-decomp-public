# InventoryLocals01 — bounded bindings in 15 current owners

Ready for independent review: 15 productive registered main C owners, 61 genuinely new declaration bindings, 230 identifier tokens, zero no-op owners and zero refinements/recounts. Counts are 22 parameters, 20 locals, 12 fields and 7 private helper typedefs. There are no export/global proposals. Exact patch SHA256: `b99b28a8391f7b59ecf3399fc33e7740ee405be6c63ef9abcec8608637e7c685`.

Source root: `/Users/jocole/misc-repos/ffta2-decomp-naming`. Parent-confirmed exact HEAD: `b7c8ec67523afb20645bea8557ce0f3568c8de2b`. Physical observations at initial freeze are 2,752 registry mappings, 2,561 canonical history rows and 24 durable scoped maps. The root captured all 15 compiler-backed pre-edit briefs: every owner is registered, score0, diff:match. The original-ROM gate for checkpoint23 subsequently passed, according to the coordinator; this author ran neither compiler matching nor a production build. The matching guide and current bodies/models were read; original disassembly is preserved for each owner.

The coordinator subsequently applied exactly AuctionLocals02's 27-owner/145-binding patch while HEAD remained b7c8ec67. Its actual owner intersection with all 91 frozen models is empty. Every selected/model/namespace hash remains identical to the initial bytes, so no source composition is required here. `_current_stage.json` records the exact approved patch/manifest hashes and verifies all 27 applied Auction proposed hashes. No later global aliases are part of this package.

## Preannounced partition and earlier-binding exclusions

The exact partition and 61 original declaration identities were announced and frozen before generating the patch or proposed sources. `inventory_locals_01_initial_partition.json` preserves paths, current-source hashes, declaration ordinals, kinds, scopes, source offsets and underlying types. All initial bytes remain unchanged.

Thirteen owners are the independently approved Game13 functions: Inventory_AdjustQuantity, Inventory_FindEntry, Inventory_GetOwnedCount, Inventory_GetEquippedCount, Inventory_RegisterUnitEquipment, Inventory_DecrementEquippedCount, Unit_ClearEquipmentSlot, Unit_SetEquipmentSlot, JobLabel_CopyTexture, JobLabel_GetAtlasIndex, ItemInfo_UploadJobLabel, ItemInfo_GetAbilityIconIndex and ItemSelect_SetItemSelectable. The only expansion is ItemMenu_CheckSale and ItemMenu_DrawItemRow, limited to exactly three previously unmapped declarations: CheckSale.b, DrawItemRow.r7 and DrawItemRow.O.f1e8.

All 24 durable maps are read with their actual schemas and normalized through the current registry. They contain 24 prior binding decisions in those two partially named owners. Each decision is resolved to its actual current AST declaration identity/type; all 24 identities are explicitly excluded from this new selection. The proposed AST retains their names, declaration ordinals and types. The three new identities are disjoint; there is no recount of already meaningful names or an earlier rename merely being refined. All other selected owners have no prior scoped rows. Existing id spellings, short loop indices and other useful names are retained.

The separately frozen visible SoundExtra05 and AuctionLocals02 partitions/maps are normalized and disjoint. Sound's 23 main EFX functions and Auction's 27 ov004 owners do not share any selected owner. The final package preserves 91 source/header models, including 90 active registered function envelopes, and 199 original namespace/history/queue inputs, plus the later supplemental parallel-scope proof.

## Inventory layout and quantity roles

Four existing private E typedefs become `InventoryEntry`; their record layout remains exactly four bytes/alignment2: existing u16 id at0, signed equippedCount at2 and signed ownedCount at3. The existing id field is retained. These field roles come from actual counter writers and consumers, rather than the public function names:

- RegisterUnitEquipment iterates the five u16 unit equipment slots at+0x44. With valid equipment ID and nonzero registerEquipment, it adds one owned copy and increments equipped byte2, capped99. Main unit creation and the ov011 template-copy path both pass1.
- SetEquipmentSlot writes the caller-selected slot and increments byte2 only when updateEquippedCount is nonzero. Its ordinary party/preset/rebuild callers pass1; the temporary preview caller passes0. It still has no added slot/null/entry guards or implicit old-slot removal.
- DecrementEquippedCount decrements positive byte2 for a valid equipment ID. ClearEquipmentSlot conditionally invokes it under the original count flag and the original unknown unit-bit tests. ov01102140d90 independently reconciles marked preview slots by decrementing the old equipment count and incrementing the new one.
- Owned byte3 is adjusted by signed delta in Inventory_AdjustQuantity and is read for purchase/sale quantities. Sale availability is owned minus equipped in both the menu and ov007 consumer; the sale filter requires owned>equipped.

The delta, selected-entry/cursor, group entry count and updated quantity receive operation-specific names. `entryCount` is the selected group's fixed array count, including empty entries, not a live-owned-item count. The mixed AdjustQuantity.r stays unchanged because it carries search success before becoming the unmet signed quantity remainder. All signedness, 0..99 clamp arithmetic, ID truncation/clamping, branches and return behavior remain exact.

The authoritative Game13 independent erratum is preserved as a frozen input. In particular, AdjustQuantity merely invokes its existing compactor for nonpositive owned count. At original ARM020f12e4/e8, the compactor returns immediately if its scan found zero positive owned counts. This scope neither repairs that behavior nor promises every empty record is removed.

## Hidden getter ABI and partial equipment view

Both getter definitions still declare `(void)`, and their `Inventory_FindEntry()` extern/call remains unprototyped/noarg exactly as before. Only the raw signed byte pointer local becomes `entryBytes`. Actual original ARM pushes r3/lr, calls entry lookup without changing incoming item-ID r0, then loads signed byte+3 or+2 with LDRSB. These exact words are checked in `_rom_proof.json`; no hidden input, prototype or signed return is repaired.

Unit_SetEquipmentSlot's existing It typedef becomes `InventoryEquippedCountView`. It intentionally remains a three-byte/alignment1 partial view: two opaque leading bytes and signed equippedCount at2. It is not expanded to the known four-byte entry and gets no new owned field. `unit`, `slotIndex`, `entry` and the counted-update input follow actual source uses and counted/preview callers.

Unit_ClearEquipmentSlot names the unit/slot parameters and the five-element `originalEquipment` snapshot. Its private inline chk helper gets `unit` and `flagMask`, established by its actual Unit_GetProperty(...,8)&mask operation. The caller's bits1/4/0x20 are not classified. Its flag parameter later becomes a loop index; r changes from dependency bits to changed-slot bits; a/b encode unclassified eligibility tests. Those bindings remain unchanged, along with all expressions, empty/failure paths and dependent-field writes.

## Job-label texture and bounded resource views

Game13's original resource extraction, tile/sprite rendering provenance and independent erratum are preserved. The original menu atlas contains job-name labels. The terminated ROM permutation selects 56 entries; eight other atlas cells and resource tails remain unclassified. JobLabel_GetAtlasIndex's input becomes `jobLabelId`; no job-class/race enum or complete global owner is introduced, and invalid wide inputs still default to index0 without a new narrowing cast.

JobLabel_CopyTexture names its integer destination address, label ID, atlas index and source/destination cursors. Loop indices and the existing base local are retained. The nested copies still transfer exactly2*8*8*4=0x200 bytes with their original source/destination increments and arithmetic. The source/destination interpretation follows actual MI_CpuCopy8 assembly (r0 input reads, r1 output writes), not its misleading old extern parameter labels; that extern remains untouched.

ItemInfo_UploadJobLabel names its input label-slot index and label ID, allocated `labelTexture`, selected `atlasIndex` and `atlasLabel` pointer. The reused local sel remains unchanged: it begins as a slot selector and is overwritten by a byte offset. The four original0x80-byte quadrant copies and0x200-byte transfer remain exact. Invalid selector still returns after the original allocation; there is no leak repair or slot-enum invention.

Two helper typedefs explicitly remain partial views. `ItemInfoGraphicsView` exposes sharedGraphicsData at+0xc; actual ItemInfo_PollSharedGraphicsLoad transfers the completed shared character allocation there. `SpriteResourceView` exposes textureOffset at+0x1c; actual sprite-load/upload code initializes that allocation offset, calls GXS_LoadOBJ with it and retains it. The second view's u8* offset placeholder is deliberately not retyped to the producer's s32. The old12/28-byte pads, exposed sizes16/32, alignment, globals and all unexposed storage are unchanged. No whole-owner/global name is proposed.

The ability helper only renames its input to `abilityId`. Its ranges and0/1/2/3 results remain numeric. Original resource sprites visually read A/R/P; this scope introduces no expanded Action/Reaction/Passive or other category labels.

## Selectability and the three new partial-owner bindings

ItemSelect_SetItemSelectable names `selectorWindow`, `categoryTable` and `selectable`, retaining the already useful id parameter. Actual window construction/handler and flag setter prove object type0x13 and the category table at+0x374. For a matching listed item in a valid selector window, the original comparison is selectable==0: ANY nonzero input, including a negative value, clears mask1. Original ARM0210cdb0/b4/b8 compares r2 with0 and sets output r3 only on equality. Mask1's ordinary confirmation rejection and text dimming are established; independent mask2 and the global bypass remain unknown and unchanged.

CheckSale.b and DrawItemRow.r7 become `equippedQuantity`; both consume the original equipped byte2 accessor in their actual call chain. DrawItemRow.O.f1e8 becomes `equippedQuantityElement`: the row callback passes that quantity to UiNumber_SetValue for this pointer, and ItemMenu_HandleItemListEvent binds the exact member to UI element7. Every already named quantity, item, price, widget, selected-index and combined-storage binding stays untouched. The original u16 itemStorage[0x500] view, all bitfields, raw display modes, numeric control IDs and flag policies are preserved.

## Strict identity, type, macro, layout and primary proof

All 230 differences are selected whole identifier tokens. Complete lexical comparison includes whitespace, comments, strings, numbers, punctuation, preprocessing and pragmas; exact reversal recovers every original byte. Unified-diff reconstruction verifies every context/removal line, hunk count/order and proposed hash. No logic, type, declaration order, cast, width, array bound, macro or ABI expression changes.

Clang targets armv5te-none-eabi. Full pre/post declaration identity and order, canonical underlying types, all 474 DeclRefExpr/MemberExpr occurrences, all58 call target/arity/callee/result types and full AST control/operator/type shape agree. Private typedef names are normalized by their actual declaration identities: all21 typedef tokens resolve to a unique unshadowed ordinary-namespace typedef, with no value/member/label collision, and the alias-ID/type graph is unchanged. These are7 new bindings, not21. All15 actual ARM record-layout pairs agree, including every field/bitfield, size and alignment. There are no macro reference edits or macro definitions changed; this scope has zero expanded macro references.

The primary verifier checks all9,945 named and anonymous module symbols, exact15 ARM registration bounds and all90 registered supporting function envelopes. It verifies83 incoming and60 outgoing relocations directly against the original source module's bytes, retaining overlay namespaces. Original main-image SHA256 is35c0a8507eb0ec8fc8b0b91796fe5ace0f49fc6a743d8d355060ad0138434330. Complete owner disassemblies, module hashes, concrete ABI/erratum words, resource copies and bounded-view layout roles are retained.

All checks pass under Python3.14.4 and system Python3.9.6; their complete mechanical results are identical. The generator also replays under3.9 against immutable proposed copies. Actual executable paths, binary hashes, versions, commands and script hashes are recorded in the validation/provenance files. Read-only Clang syntax/AST/layout inspection was explicitly authorized; no production source/config/docs/records/Git/build/runtime state was changed. Root owns independent review, exact application, post-edit MATCH checks and the original-ROM gate.

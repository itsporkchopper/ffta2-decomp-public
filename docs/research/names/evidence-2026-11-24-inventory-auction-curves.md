# Inventory, Auction and effect-curve naming evidence

Checkpoint23 applies46 reviewed symbol names(45 functions,one complete4-byte data object) and92 scoped bindings across27 registered owners. Original author reports below are historical verbatim records; their overclaims are superseded by the authoritative independent errata. Exact canonical inputs are game_unresolved_01_reviewed.tsv SHA25692886580c1cc817f40dbad946b673f065ae5f55dc5df05ccad5474f7b704dc2a and overlay_extra_02_reviewed.tsv SHA25689fd90acf52fb2a23fdb7542fbbe8cfb5ff3d5335939a69c4f00ee3f13b777c8. Names/actions/order are unchanged;two Game and nine Auction reasons are corrected. Existing production identifiers require no correction; see the complete source/map/getter audit below.

## Authoritative corrections

[Inventory erratum](game_unresolved_01_independent_erratum.md) and [Auction erratum](overlay_extra_02_independent_erratum.md) have exact companion JSON copies. Both reports follow verbatim.

# GameUnresolved01 independent reason erratum

The frozen original package remains unchanged. The reviewed TSV preserves all13 old/new symbols, actions and order; only reasons on rows1 and13 differ.

1. Inventory_AdjustQuantity calls the existing compactor when owned byte3 is nonpositive. The compactor returns immediately when the group contains zero positive byte3 counts (original ARM020f12e4/e8), so an unconditional claim that it removes empty entries overstates its behavior. The reviewed reason records that early return.
2. ItemSelect_SetItemSelectable passes c==0 to the mask1 setter. Every nonzero input clears the mask, including negative inputs; the reviewed reason says “Nonzero” in place of “Positive.” The global bypass and independent mask2 remain explicit.

Original TSV SHA256: `c08e8d75bf7a6eaf64845990f202df52168a005069e4441e46dfb8ceb4cc5e87`.
Reviewed TSV SHA256: `92886580c1cc817f40dbad946b673f065ae5f55dc5df05ccad5474f7b704dc2a`.

Apply the reviewed input only. Preserve the original author report and link this additive erratum.

# OverlayExtra02: authoritative independent evidence erratum

**Use `overlay_extra_02_reviewed.tsv` and this erratum for acceptance.** The original author package remains historical and byte-exact. This erratum supersedes every affected numeric or default/initial-selection interpretation in the original TSV, evidence, candidate English, ABI contracts, reasoning/generator text and preserved pre-global-addition copies. It changes no name, kind, original `fix` action, row order, source, type, argument, policy or original behavior.

Original TSV SHA256: `bb30d31ac5ecaf7eeed4062230df31433039e4c6c1c5a16b48f7769924739322`.
Reviewed TSV SHA256: `89fd90acf52fb2a23fdb7542fbbe8cfb5ff3d5335939a69c4f00ee3f13b777c8`.
Exactly9 reason columns change; all33 first-four-column tuples and order are identical. `overlay_extra_02_independent_reason_diff.patch` and `_reason_corrections.json` prove that limited change. The original evidence SHA256 remains `5c65175853a4ff78bcd1f091e726c1a170986d925a1af223ba3a7fe87308a7b8`; original final metadata remains `a6aa5090f36e1637dd6a48809274f414051308b81d1caaceea66bd393a8b546f`.

## Exact numeric values

| Historical shorthand | Proven original value and interpretation |
|---|---|
| `200-byte` icon staging allocation/copy | `0x200` bytes =512 bytes, in both allocator and final memcpy operands |
| `80-byte` icon conversion/stride | `0x80` bytes =128 bytes |
| Character-buffer offset `+6000` | `+0x6000` bytes; no new owner/extent claim |
| Glyph tiles beginning `300` | `0x300 + tile*4`, followed by+1/+2/+3; row stride32 remains decimal32 |
| Special bidder `ID20` | Raw ID `0x20` =decimal32; its gameplay subtype remains unknown |
| Quad depth `300` | Decimal300 =`0x12c`, unlike the glyph's `0x300`; raw coordinate/depth units remain unclassified |
| Requested animation `19` in the original prose | `0x19` =decimal25; the updater's other literals remain0 and4 |
| Special input `100`, alongside masks `400/800` | Masks `0x100/0x400/0x800`; the actual bit1/bit2 branches remain1/2 |
| Primary tilemap descriptor offsets `48/70` and transfer kinds `18/1a` | Offsets `0x48/0x70`; transfer kinds `0x18/0x1a` through the actual queue helper |
| Bidder record stride `118` | `0x118` =280 bytes |
| Description IDs `ac44/ac45` | Raw u16 values `0xac44/0xac45`; exactly4 bytes total |

The stored palette-index increment13 is decimal13 (`0x0d`), not `0x13`. Sixteen-by-sixteen dimensions, six bidders/rectangles, four slots, 16 entry markers, eight-byte order records, 12-byte sprite records and the decimal byte counts96/116/20 remain as proven. No blanket numeric reinterpretation is authorized.

The staging quirk is specifically **five*128 =640 possible conversion bytes versus512 allocated/copied bytes**. `0213dc64` requests heap6 size`0x200`, then advances destinations by`0x80` while source loop permits up to five nonzero entries. The actual `02085c0c` conversion with a=0,b=3,w=h=16 makes2x2 tiles and eight4-byte row copies per tile through `02085b60`, covering exactly128 bytes. Final memcpy still copies only`0x200` bytes to buffer+`0x6000`. No allocation enlargement, zero-fill, valid-input-count guarantee, new bounds guard, reachability claim or diagnosis is part of this review.

## Stored comparison-choice index: no inferred default policy

Both `Auction_ShowChoiceMessageWithDescription` and `Auction_ShowChoiceMessage` compare the live `Obj_GetChoiceIndexById` result with `func_02053d0c`'s result. For the actual created message-window kinds0/1, that helper reads the byte at object+`0x31b`; kind2/null paths return0. The matched text setup `020502c0` passes object+`0x274` to `0204d770`. In its text control8 case, argument1 stores the current choice-entry index at embedded+`0xa7`, i.e. object+`0x31b`. Fresh original ARM at`0204d90c` is `STRB r0,[r9,#0xa7]`; getter instructions`02053d3c/44` read`[r0,#0x31b]`.

That is sufficient for **stored marked comparison-choice index**. This review does not establish that it is the initial/default selection, a confirm/cancel answer, a yes/no meaning or any gameplay policy. The two revised TSV reasons use `stored comparison choice index`. All original prose describing `default`, `current/default`, `default-choice restrictions`, or an initial-selection interpretation of that same field is superseded, including replicated per-owner ABI/candidate/script strings. The actual comparison, opposite-index restriction, state codes, description updates, retry loop and return Boolean remain unchanged. Python runtime provenance strings containing the unrelated word `default` are not semantic claims and remain untouched.

The exact affected historical occurrences are indexed in `overlay_extra_02_independent_erratum.json`; none is rewritten. The two additional parser/reset source models are preserved separately under `_independent_support/`, with registration/ROM/source hashes in the proofs. No new function or field name is proposed for them.

## Landed identifier impact: positive audit, no code correction

A separate lexical search covered all7,640 current production source/header files and all140 durable or recursively preserved scoped maps. It found151 actual identifier occurrences containing default/initial,18 distinct identifiers. All five unique matching mapped bindings are unrelated: ItemSelect_CreateWindow.initialState (field and parameter), SDK ROM defaultDmaNo (field and parameter), and the sound defaultSequencePlayer local. ItemSelect's initialState is the actual opaque incoming0x88-byte initialization block copied into parent+0x86 (or cleared), not the message-window comparison byte or a default-selection promise. The other two belong to independent FS/sound objects. Initializer flags, runtime startup APIs and initial-loop labels likewise do not name this comparison marker.

All seven direct func_02053d0c call sites in five files were inspected. None of those files contains a default/initial-named identifier; the producer/getter/reset/setup definitions retain opaque fields. Prior Auction28 scoped maps have **zero** default/initial target bindings. The raw text searches and identifier-column/lexical inventory are preserved in `_independent_production_*` artifacts, with dynamically repeated Python3.14.4/3.9.6 proofs. There is no confirmed already-landed identifier/field affected by this narrowed meaning, no source patch is required, and no deferred corrective code work is being silently left behind. The correction applies to the nine new reason rows and the historical research prose/contracts enumerated above.

## Subsequent exact Curve27 composition

After the baseline review, the coordinator applied only the separately reviewed Curve27/92-binding patch, leaving HEAD923799fd, all global namespaces, registry/history and these33 proposals unchanged. The independent compatibility replay proves exactly27 expected base-to-proposed source hash changes across the7,640-file inventory, zero intersection with the316 OverlayExtra02 models, all67 namespace inputs unchanged and all140 scoped-map hashes unchanged. A fresh complete lexical replay has exactly the same151 default/initial identifier occurrences and the same positive no-production-correction result. Baseline author and independent proof files remain intact; the additive `_independent_curve_compatibility*.json` artifacts record this stage on both runtimes. This is not a source edit by the reviewer.

## Inventory and item-menu original author report

Historical verbatim record; corrections above are authoritative.

# GameUnresolved01 — targeted closure evidence

Read-only research; 13 new function-name candidates, no globals, source edits, ledger edits, Git, compiler/build or runtime actions. Independent approval and the integrator's normal application/gate remain required. Seven hard cases were examined: inventory comparison count, shared label atlas, ability icon range classifier, unit-property icon classifier, pricing policy, saved item bit, and selector row policies. The first three and the ordinary mask1 selection behavior now have operation-level closure. Remaining enum meanings, flags, complete owners and resource tails stay unclassified.

## Frozen source and historical provenance

Final current source/config/registry/ledger root: `/Users/jocole/misc-repos/ffta2-decomp-naming`, parent-confirmed HEAD `923799fd729ce7296cc191a1d626724b4b39229b`. Its exact authorized composition is ec33fe60 + item_selector_locals_01 (39 owners/261 bindings) + transform_locals_01 (35 owners/168 bindings) + landing22_verified.tsv (40 substitutions/moves).

`game_unresolved_01_discovery/` preserves 7,712 initial files, including every source, config, include and the selected history/registry inputs. `game_unresolved_01_current/` freezes the same current files. The first manifest's claimed pre40 stage was stale: actual bytes already contain all40 aliases, 39 renamed function paths, zero old40 source tokens and all2,515 canonical rows. The separate `game_unresolved_01_stage_correction.json` records this observation and the untouched original/current manifest hashes. No raw snapshot or historical manifest was corrected in place. The validator compares every actual byte and verifies all74 exact scoped proposed owners through the40-name substitution map; its conclusions do not rely on that earlier stage label. Discovery/current source and config bytes are equal.

The original Game05/Game06/item-selector unresolved tables are unchanged. `game_unresolved_01_original_leads.json` preserves each applicable exact row and both file/row SHA256 values. `game_unresolved_01_history_final.json` scans the full canonical history and all accepted queued out/verified tables: none of these13 candidate symbols has a prior decision row or accepted queued overlap. No historical drop is being replaced. The separate candidate table is not a ledger amendment. Source/include word and case-insensitive destination checks pass; read-only `rename.py check` reports13 valid,0 refused.

## 1. Inventory byte2 is the equipped count

The complete four-byte entry view is `u16 itemId; s8 equippedCount; s8 ownedCount`. Names here describe evidence, not a proposed type/layout edit. `020f1220` returns SaveData_GetMainBlock()+0x1c3c. `020f1234` selects groups of412,19 or204 entries by the input ranges and returns base, base+0x670 or base+0x6bc. The first group's bare C `return;` preserves the pointer in r0 in the actual ARM; no ABI repair is proposed. The three group subtype labels are not inferred from numeric ranges.

`020f1494` bounds input to1..634 and scans the chosen group for its ID. `020f1358` finds/creates an entry, adds a signed delta to byte3, clamps0..99, returns the unmet signed remainder and invokes empty-entry compaction. The price/payment branches in ItemMenu_RunItemList call it with positive quantity on purchase and negative quantity on sale. Consequently its name is **Inventory_AdjustQuantity**, not a claim that it returns the new quantity. Search/find is **Inventory_FindEntry**.

Actual byte2 writers establish the equipment domain:

- `020f154c` reads five u16 equipment slots at unit+0x44. For valid IDs1..411 and a nonzero flag it adds one owned copy through1358 and increments byte2 up to99. Main020ba924 calls it after constructing/initializing a unit; ov01102140700 calls it after copying a whole0x11c unit template into a new unit. Both pass1. Candidate: **Inventory_RegisterUnitEquipment**.
- `020f19b0` writes the caller-selected unit equipment slot, incrementing byte2 up to99 only when its flag is nonzero. Its four callers are main020b89a0 (clears equipment, rebuilds unit, restores compatible slots with flag1), ov011021394a0 (selected party entry, clears dependencies then assigns with1), ov011021414e8 (clears slots then loads a five-item preset with1), and ov01102133d98 (temporary preview, flag0). It has no slot bound/null guard or implicit old-item removal; preserve those quirks. Candidate: **Unit_SetEquipmentSlot**.
- `020f15c4` decrements positive byte2 for a valid equipment ID. Its sole direct caller020f16a0 clears a validated slot and calls it only when its count flag and three still-unknown unit-flag tests permit. Invalid input returns0; valid input returns1 even if no entry was present. Candidates: **Inventory_DecrementEquippedCount**, **Unit_ClearEquipmentSlot**. Clear also clears dependent ability fields and returns a changed-slot mask, not a success boolean.
- ov01102140d90 is a separate reconciliation writer: for each marked changed equipment slot, it decrements byte2 of the saved old item, adds one owned copy of the current item, increments its byte2 and clears the changed-slot mask. This is why preview changes must not be counted twice. It is support evidence, not an added candidate.

All references to entry/group/root accessors were read, including020b77a4,020f12a4,020f1a04/1a50/1aac/1afc/1b68/1bb8/1cc8/1de8/1f18, ov0080213429c and ov01102140d90. Other accesses count/filter owned entries, copy/reorder whole four-byte entries or retain entry pointers. The direct counter mutations above are distinct from ItemData bitfields with coincidentally similar local field spellings.

All direct clear callers are accounted for:020f160c iterates all five slots with count1;020f1644 removes a matching item;020b8920 clears dependent equipment;020f1850 clears the chosen slot and conditional dependencies with its forwarded flag; ov01102135068 uses1 for the ordinary party path and0 for its preview path. The unit flag bits1,4,0x20 and special ability IDs are not named.

`020f151c` and1534 both declare `(void)` in matched C but receive a live item ID in r0. Original ARM is decisive: push {r3,lr}, immediate BL1494 without modifying r0, then LDRSB at+3 or+2. Candidate names **Inventory_GetOwnedCount** and **Inventory_GetEquippedCount** preserve those incomplete declarations and externs. The exact words are replayed by the validator and disassembled in `_asm/`.

`ItemMenu_CheckSale.b` equals this equipped count, compared with ownedQuantity. ItemMenu_RunItemList's maximum sell quantity is owned minus equipped; ov0070213df14 independently computes the same difference.020f1cc8 includes a saleable entry only when owned byte3>equipped byte2. ItemMenu_DrawItemRow.r7 also receives1534. These close the earlier scoped-local gap, but this package does not amend that already-applied scope; any future binding change requires its own exact proposal/review.

## 2. The shared atlas contains job-name labels

Offline extraction follows the actual registered models func_0201f590 (37-based hash),0201fa3c (PC collision nodes and word offsets), FileEntry_Alloc/OpenPacked (outer file and six-byte packed entries),0201f850 (compression dispatch), SystemData_LoadTable, MenuGraphics_BeginResourceLoad and the actual finish/load consumers. No emulator or shared runtime state was touched.

`game_unresolved_01_resources/extraction.json` records PC input hashes, virtual paths, physical PC offsets, raw current/next packed-index entries, entry offsets, enclosing pak bounds, type/compression, declared lengths and extracted hashes. All selected entries are type0/uncompressed; no decompressor output is used as semantic evidence. For example, original `menu/nc_rom/us/nc.pak` entry64 begins at PC offset82215160, occupies32800 bytes and has SHA256 cefa24aa9ce2ecde4045822e60279c27a70ace951ac8be2d66c661a13b661e0c. The corresponding packed index is540 bytes at43382092 with SHA256 3d41519f7a036fa09cf8fd30def0f096871d1964d438bd3190483f605eddb11c.

MenuGraphics_FinishCharacterLoad copies four u32 header values, then the declared character payload starting+16. Entry64's values are32,32,4,32768: a32x32 tile,4bpp payload. Decoding standard8x8,32-byte tiles yields the256x256 original image preserved as `resources/menu/nc_rom/us/atlas_tiled_preview.png`. A grayscale palette displays the original glyphs without changing them. It visibly reads Soldier,Warrior,Paladin,Fighter; Gladiator,Dragoon,Defender,Templar; and the subsequent job names. The56 selected labels end with Flintlock,Sky Pirate,Dancer,Agent. Eight additional atlas cells are not selected by the terminated permutation; this does not establish a complete global owner. The16 bytes after the declared payload remain unclassified.

The first `atlas_exact_copier_preview.png` was an unsuccessful display interpretation of a UI texture buffer; it is retained as research history and never used for semantics. `game_unresolved_01_render_resources.py`, the full tiled preview and `rendering_provenance.json` are the verified decode chain.

The exact original permutation at0211e894 has56 nonzero input IDs then0. `0210dd54` searches it and returns the matched index, defaulting to0. Its only function callers are020a5450 and0210e294; the array also has a separate direct consumer02112384. That consumer iterates each permutation ID through SystemData table36 (`020cb888`,58x4 bytes), UnitData_GetProperty and the job-availability/compatibility tilemap display. The independent item-ability producer020efde8 puts ItemData bytes+1b/+1c/+1d into its twelve-byte result rows at+9. Those exact values feed the lookup in both shop and party ability-learning panels. The original table36 extraction is232 bytes, SHA256 65690c9a7162b3172b6ae37f6c4a6dfd94ff600c5aa7c2df103c2e20e8629285; its rows map a label group to up to four unit-type records. No generic integer-to-job assumption replaces the visible resource and consumer proof.

Candidates:

- **JobLabel_GetAtlasIndex** for0210dd54: searches this label-ID permutation; missing IDs fall back to the first label index.
- **JobLabel_CopyTexture** for020a5450: copies a fixed0x200-byte label texture with the exact nested row/block permutation. Shared callers are ov00802139208 and ov01102136d0c, each using the producer's row+9 metadata. It is a shared helper, not exclusively ItemInfo-owned.
- **ItemInfo_UploadJobLabel** for0210e294: selects the same atlas entry, copies four0x80-byte quadrants into an allocated0x200-byte buffer, queues OBJ transfer0x23 at texture offsets0x2b00/2f00/3200. Only ItemInfo_DrawItemStats and ItemInfo_DrawSprites call it. Its existing invalid-selector early return after allocation is preserved, not fixed. Slot/mode enum values receive no new labels.

## 3. The ability classifier selects A/R/P icons

`0210f888` maps1..0x335 ->1,0x336..0x352 ->2,0x353..0x37a ->3,else0. The only callers, ItemInfo_DrawItemStats and ItemInfo_DrawSprites, add sprite-list base0x19 and draw that list from resource entry0x2b. This proves its UI operation without assigning gameplay category names to the numeric ranges.

The actual sprite resource entry43 is23296 bytes, SHA256 d9bf85e6298b70bafe5ab123a1943c585d4c46e4d5e186edf21e61a86ed91806. MenuGraphics_FinishSpriteLoad's packed20-byte records and three copy ranges establish list/shape/size/palette/attribute fields. It has63 lists; after their7256-byte header/record region, two u32 values precede16032 texture bytes. Lists26/27/28 contain one16x16 sprite each, tile indices188/192/196 and palette banks14/14/13. Entry42 supplies the declared512-byte palette, SHA256 2dea7da6699fa3fbfec95e745ae58eb196c91866022c93c053143326fc035110. Its20 unconsumed trailing bytes remain unclassified.

The original palettes and indexed tiles render **A**, **R**, **P**, preserved in `resources/menu/nc_rom/us/ability_category_sprites.png`. Rendering descriptors, exact packed bytes and output hashes are in rendering_provenance.json. Candidate **ItemInfo_GetAbilityIconIndex** names that relative icon-index operation. The letters are not expanded to Action/Reaction/Passive or any inferred enum in this package. Invalid ID0 uses the preceding default list25.

## 4. Unit-property icon range — still open

`0210f8ec` reads selected-unit property5, maps1..7 to0..6 and everything else to7. ItemInfo_DrawUnitStats adds0x1d before drawing. Unit_GetProperty proves property5 is unit byte+7;020b9360 initializes it from Unit_GetDataProperty selector0x5a, and UnitData_GetProperty maps that selector to UnitType table1 byte+0xe. Original table1 is163x72=11736 bytes and is preserved with hash852fb6c272df2fa30264bbd9888e3d6fa26b0cc3add1d345cf94ca4c7780393c. Other readers compare it while filtering possible unit types and resolving ability learning. These observations establish a unit-type grouping, not an exact race/species enum.

Remaining lead: join each actual table1 grouping to explicit localized text or a full sprite/record initialization model independently naming the seven groups. The now-extracted sprite entry43 has lists29..36 readily available for that work. No race name or generic UnitType property substitution is proposed; the existing UnitType record index is a different field.

## 5. Price comparison policy — still open

`0210ac3c` tests020e8900(SaveData_GetByteVariable(0x16))==0x20. Its three callers multiply purchase price by0.8, sale price by1.2 and a separate020f4f40 service value by0.5. Consequently a narrow exclusive shop discount/perk name would misstate its consumers.

020e8900 preserves the input in r5, forwards incoming r0 to020e89b4 despite the noarg C extern, forwards the returned group index unchanged in r0 to020e8a70, then uses the same group for8a94. It returns0x20 when saved group flags&1 or&2 is nonzero; otherwise it reads saved byte variable location+0xa9. These hidden inputs are visible in original ARM `_asm/func_020e8900.txt`.

020e89b4 searches eight16-byte SystemData table32 records, comparing a location ID against byte0 and bytes8..12. The original128-byte table is preserved (cc4b9bf282118d550f4ff8526cde706ca0cae9516e947e8d8de8a68ce5a707e8).020e88e8 reads the location+0xa9 value;020e8948 writes it. ov00502137bdc copies saved auction result bytes at+0x14+location into that persistent value and counts how many equal0x20. ov004 uses that value to choose participant/name/status UI; Msg_GetString's special message0x32e8 forwards020fa2ac(1,0), which returns metadata+0x18.

This is stronger auction/location provenance but does not independently prove the full meaning of participant0x20, metadata+0x18 and the two override flags. Calling it a plain ownership test would omit overrides. Remaining lead: join auction's actual player-input participant construction, winner propagation and explicit name-entry metadata field, then prove both group flag setters. No pricing policy name is proposed.

## 6. Saved per-item bit — still open

0210a4d8 and0210a534 read/write saved byte variable ((itemId>>3)+0x201), bit(itemId&7), for IDs1..411. All writer paths are enumerated: ov00802134fe0 sets it after a successful shop recipe/result sequence; ItemMenu_RunItemList clears it after a nonzero purchase;0210a828 temporarily clears it and sets per-item restoration bit0x80;0210a8b8 restores it when the corresponding low-six-bit count reaches0. ItemMenu_DrawItemRow shows list element0x2d from this bit outside sale mode; ItemMenu_HandleItemListEvent binds that element at listPanel+0x1fc.

These facts do not distinguish newly available, not-yet-purchased, unlocked or another marker. It is also distinct from020f2058/2088's saved bit plane at020bd270()+0x25a8 and the separate restoration mask0x40. Remaining lead: decode the actual item-list DSL/image backing element0x2d and connect initial-save/synthesis stock initialization to explicit text or a fully established acquisition state. No new/seen/unlocked name is proposed.

## 7. Shared selector row policies — mask1 closed, mask2/override open

0210cd8c requires object type0x13, obtains its category table at+0x374 and calls ItemSelect_SetItemFlags(item,mask1,c==0). It does not assign a new category or item kind. ItemSelect_SetItemFlags only changes the matching listed item's byte. The row callback0210b5e4 dims its message element when mask1 is set. ItemSelect_HandleWindowEvent event13/0x8001 returns1 for that mask before setting the successful selection result. Actual020b472c confirmation dispatch distinguishes callback0 (normal confirmation) from nonzero (rejection path), through020b3630 and the existing handler forwarding.

Its sole wrapper caller, ov00802134cfc, first disables all listed items with c=0, then enables each candidate recipe ingredient ID with c=1. Candidate **ItemSelect_SetItemSelectable** accurately describes this ordinary positive/zero input contract. No recipe-only owner is imposed on the shared helper. Global data_021325dc==1 bypasses the check; this independent input remains unknown, and no unconditional permission claim is made.

0210cdcc independently toggles mask2. Its sole caller ov00802137bdc clears the previous recipe ingredient's mark and marks a newly chosen one. The row callback shows element0x2c from mask2. That is enough to trace a visual mark, but not to classify every policy or name the actual graphic. Remaining lead: decode that element and prove the global bypass's callers before proposing flag labels or the second wrapper name.

## Validation and practical limits

`game_unresolved_01_validate.py` replays all frozen-file hashes, all74 strict scoped proposed sources through the40 aliases, all2,515 canonical history rows and40 registry suffix pairs; it checks all9,945 named and anonymous module symbols. All13 candidate C sources are complete registered main ARM envelopes with exact start/end, contained symbols and previous/next neighbors recorded. It verifies31 outgoing and80 incoming config relocations directly against original module bytes, retaining overlay namespaces, and seven decisive ABI words. Original main-image SHA256 is35c0a8507eb0ec8fc8b0b91796fe5ace0f49fc6a743d8d355060ad0138434330. Actual disassemblies and module image hashes are preserved.

The entire current source tree was frozen, so every direct candidate reference, supporting model and original expression/type/layout/macro/ABI quirk remains reviewable. No candidate changes parameters, fields, types, logic or resource/storage bounds. This research validates naming evidence and unchanged snapshots; it does not replace the integrator's independent semantic review, function MATCH checks or full original-ROM gate.

## Inventory and item-menu independent report

# GameUnresolved01 independent review

PASS for the13 exact function-name pairs in `game_unresolved_01_reviewed.tsv`; no globals or name rejections. Two reason-only corrections are required. Original frozen TSV, evidence, validation and final manifests remain byte-exact.

Apply input SHA256: `92886580c1cc817f40dbad946b673f065ae5f55dc5df05ccad5474f7b704dc2a`. Original input SHA256: `c08e8d75bf7a6eaf64845990f202df52168a005069e4441e46dfb8ceb4cc5e87`.

## Individual decisions

| Old | Approved name | Decision |
|---|---|---|
| func_020f1358 | Inventory_AdjustQuantity | Approve; reason corrected |
| func_020f1494 | Inventory_FindEntry | Approve |
| func_020f151c | Inventory_GetOwnedCount | Approve |
| func_020f1534 | Inventory_GetEquippedCount | Approve |
| func_020f154c | Inventory_RegisterUnitEquipment | Approve |
| func_020f15c4 | Inventory_DecrementEquippedCount | Approve |
| func_020f16a0 | Unit_ClearEquipmentSlot | Approve |
| func_020f19b0 | Unit_SetEquipmentSlot | Approve |
| func_020a5450 | JobLabel_CopyTexture | Approve |
| func_0210dd54 | JobLabel_GetAtlasIndex | Approve |
| func_0210e294 | ItemInfo_UploadJobLabel | Approve |
| func_0210f888 | ItemInfo_GetAbilityIconIndex | Approve |
| func_0210cd8c | ItemSelect_SetItemSelectable | Approve; reason corrected |

## Findings and primary semantic proof

The frozen original package remains unchanged. The reviewed TSV preserves all13 old/new symbols, actions and order; only reasons on rows1 and13 differ.

1. Inventory_AdjustQuantity calls the existing compactor when owned byte3 is nonpositive. The compactor returns immediately when the group contains zero positive byte3 counts (original ARM020f12e4/e8), so an unconditional claim that it removes empty entries overstates its behavior. The reviewed reason records that early return.
2. ItemSelect_SetItemSelectable passes c==0 to the mask1 setter. Every nonzero input clears the mask, including negative inputs; the reviewed reason says “Nonzero” in place of “Positive.” The global bypass and independent mask2 remain explicit.

Original TSV SHA256: `c08e8d75bf7a6eaf64845990f202df52168a005069e4441e46dfb8ceb4cc5e87`.
Reviewed TSV SHA256: `92886580c1cc817f40dbad946b673f065ae5f55dc5df05ccad5474f7b704dc2a`.

Apply the reviewed input only. Preserve the original author report and link this additive erratum.

The inventory names follow actual unit equipment slots, counted and preview callers, byte2 writers/removers/reconciliation, and owned-byte3 buy/sell updates. The original getters preserve incoming r0 across their immediate lookup BL; the group selector also preserves the returned pointer at its bare C return. Unknown unit flags, missing guards, signed counts, return values and dependent-field behavior remain unchanged.

I independently implemented the original37-hash/9-byte PC-index collision lookup and six-byte packed-entry decoding from the registered source models and original ARM. All14 selected extraction records reproduce exact offsets, enclosing bounds, raw index rows, compression type0, sizes and SHA256 values. Fresh stdlib4bpp tile decoding of original entry64 visibly gives the56 job labels. Original entry43 packed20-byte→runtime16-byte conversion, sprite shapes/sizes/tile indices and entry42 palette banks independently render A/R/P. No secondary art or gameplay enum expansion is used.

The lookup permutation contains56 distinct nonzero IDs then0, all within table36. The actual resource loader/retained pointer, lookup, producer row+9, shop/party shared copier and ItemInfo uploader form a connected primary chain. Atlas tail16, palette tail20, eight unselected cells and incomplete global ownership remain unclassified. The initial failed author preview is retained history and is not semantic evidence.

Selector mask1 is an ordinary per-item selection policy: type13/+374 wrapper, first-match setter, dimmed row text, original callback rejection and normal confirmation forwarding. Any nonzero enable input clears the bit. The global byte==1 bypass is explicit; mask2 and whole flag policy are not renamed.

## Independent mechanical proof

I verified all52 final artifact entries, all7,712 discovery snapshots, all7,712 current snapshots and exact present physical paths/bytes, all74 strict scoped base/proposed/patch reconstructions followed by all40 namespace substitutions, all9,945 module-qualified symbols and7,626 function bounds, complete registered envelopes and neighbors for all13 candidates,23 supporting model hashes, all original lead rows/history input hashes, canonical2,515 and registry2,706 entries, case-fold destinations and all current accepted candidate queues. Candidate old/new IDs have no prior history or accepted queue overlap. The first manifest label is stale; actual discovery bytes already include all40 aliases/39 moves and2,515 ledger rows. Both historical manifests and raw snapshots remain unchanged.

All31 outgoing and80 incoming configured edges were independently parsed and decoded against the correct original module ROM. Fresh objdump output reproduces every decoded line of the22 preserved disassemblies. The seven author ABI words plus compaction early-return word were checked directly. Production function bodies, types, layouts, declaration order, macros and ABI quirks are unchanged; this batch proposes names only.

Both invoked interpreters passed the complete independent audit. Dynamic provenance records the actual executable, real path, version and UTC for `python3` and `/usr/bin/python3`; both resolved to Python3.9.6 in this environment. Their proof results are identical after removing provenance. No author validator or extractor was imported or executed.

## Limits

This is baseline naming approval, not source application, owner MATCH testing or a full-ROM gate. Only the13 reviewed pairs are approved. Six unresolved lead rows are retained; group/race/category enum expansions, saved-bit meanings, pricing override policy, selector mask2/bypass and resource/global tails remain deferred. No production or Git/build/runtime action was taken.

Artifacts: independent verdict/proofs JSON, this report, reviewed TSV, additive erratum MD/JSON, two runtime mechanical proofs, fresh qualified original disassembly and independently decoded primary-resource images.

## Inventory and item-menu preserved follow-up leads

```tsv
func_0210f8ec	Unit property5 is byte+7, initialized from UnitType table1 byte+0xe; values1..7 choose sprite lists29..35, else36.	Join the extracted163x72 original unit-type records and sprite lists29..36 to explicit localized group names; do not call the field race/species from numeric range alone.
func_0210f888 expanded range enums	Actual original sprites26/27/28 visibly read A/R/P and prove an icon index; their expanded gameplay category labels remain unproved.	Trace range-specific battle/learning consumers and explicit localization before expanding those letters; neutral ItemInfo_GetAbilityIconIndex is separately proposed.
func_0210ac3c	Auction/location saved value is compared to0x20 after two group-flag overrides; three consumers modify buy,sell and service amounts.	Prove auction player participant0x20, winner propagation, metadata+0x18 name field and both override-flag setters before ownership/discount/perk names.
func_0210a4d8 / func_0210a534	All writers, temporary clear/restore paths and list element0x2d consumer are known; bit is set after recipe/result success and cleared on purchase.	Decode the actual item-list DSL/image element0x2d and initial-save/acquisition initialization; distinguish the separate020f2058/2088 bit plane before new/seen/unlocked labels.
func_0210cdcc / data_021325dc	Mask2 shows row element0x2c for a chosen recipe ingredient; global byte==1 bypasses ordinary mask1 confirmation rejection.	Decode element0x2c and trace every global-bypass caller; do not expand visual mark, unknown policy or whole-owner global semantics.
resource and global tails	Entry64 has16 bytes after its declared character payload; entry42 has20 bytes after the declared palette; terminated permutation selects56 of64 atlas cells.	Keep all unconsumed storage and unselected cells unclassified; no whole-owner global candidates or padding labels.
```

## Auction original author report

Historical verbatim record; corrections above are authoritative.

# Overlay extra02: Auction operation cluster

**32 proposed functions and1 whole4-byte global**,33 accepted proposals,0 rejected output rows;8 explicit unresolved leads. Naming/main baseline **923799fd729ce7296cc191a1d626724b4b39229b**. Source/config root `/Users/jocole/misc-repos/ffta2-decomp-naming`. TSV SHA256 `bb30d31ac5ecaf7eeed4062230df31433039e4c6c1c5a16b48f7769924739322`. No production edits,Git mutation,config adoption or builds.

## Partition and immutable inputs

The inventory found99 remaining anonymous ARM functions in ov003 and105 in ov004. Existing named Auction sprite,graphics,bidder and resource APIs plus actual original consumers establish ov004 identity. No subsystem role is inferred from an overlay number. Root received the exact32-owner ov004 partition before deep review;no main classifier or transform owner is reserved. The selected cluster covers resource/tilemap/message/icon lifecycle plus established bidder order,slot input and sprite-context requests. Unknown category,policy,widget and mode meanings remain explicit leads.

The original initial partition and32 owner snapshots were taken at ec33fe60 plus Selector39/261,Transform35/168 and approved40 global substitutions. The coordinator then committed923799fd and confirmed those production bytes were unchanged;all32 initial hashes were rechecked. Gate22 was subsequently reported as original-ROM PASS by the coordinator. This worker ran no build and claims no gate for the proposed new names.

The final package freezes **316 C source dependencies** and **67 config/registry/history/header inputs**. Source closure includes selected owners,all textual callers,actual primary models and their direct C callees. Current copies and immutable originals are checked by hash. All21 ARM9 module symbol/relocation/delink sets are included in the audit,with raw module identity recorded independently of shared load addresses. There are no production changes to reconcile during this freeze.

## Exact four-byte global amendment

An additive amendment adds only data_ov004_0213dd88 -> gAuctionChoiceDescriptionMessageIds. It does not change the32 function partition. Original ShowChoiceMessageWithDescription declares constu16[2],copies both elements and selects their IDs for the second message window as the choice changes. Original LDRH at021387c4 and LDRH[base+2] at021387c8 consume both halfwords. The exact raw values are0xac44/0xac45.

All configured symbols,named and anonymous,place the next boundary at0213dd8c:the interval is exactly4 bytes. The typed2-element reads cover all4 bytes;there is no string terminator,alignment rounding or unclassified tail. There is one configured symbol at the start,no interior symbol or alias,and all21 modules contain exactly one qualified incoming reference:ov004 word02138acc ->0213dd88. No interior or ambiguous cross-overlay target exists. The declaration/consumers were already in the original frozen selected owner021387ac;all original input snapshots remain unchanged. `_partition_amendment.json` binds the original freeze and the bounded proof. The new name is proposed for independent review.

By comparison,the following hit-rectangle interval starts0213dd8c and ends0213de00. Original registration consumes96 bytes,but the configured interval is116 bytes. Those extra20 bytes remain unclassified;no whole-table global name is proposed. Previous padded-string and sprite-pointer tail leads likewise remain deferred. No prior canonical-drop decision is superseded.

## Resource reads and actual hidden ABI

StartResourceRead uses the actual8-entry Auction filename table and original localized/shared path formats. Only indices6/7 use the localization formatter. It opens the file,stores the handle,reads its size,allocates heap6 storage,starts asynchronous read and returns the buffer. A zero size deliberately leaves the caller size output untouched;there is no added error handling or bound.

Original021369fc BL FileEntry_Open returns the handle in r0. STR r0,[r7] at02136a00 stores it without changing r0;the immediate BL FileEntry_GetSize at02136a04 therefore forwards that same handle despite the(void) draft. Original GetSize reads[r0+8]. Actual allocator third literal3 is unused;fourth0 requests signed alignment-32 and nonzero requests+32 when allocation proceeds. Raw sign/absolute-size arithmetic,wrapping and null behavior remain exact.

UpdateScriptAndBlinkSprites resumes the saved VM and performs teardown only after result0. Original ScriptVm_Destroy loads vm+2c4 program into saved r5,frees the VM,then returns that program in r0. The next caller BL at021365d8 passes this returned program straight to Mem_Free. The void destructor and zero-argument free externs are underdeclared;the name/evidence do not turn this into a second free of the VM. Saved VM handle is then cleared. The original task argument is forwarded as an extra unused input to the blink updater.

Runtime file identities from original ov004 pointer words:
- Index0,pointer0x213dec4:`Auc_Tip.tex`. Logical string identity only;no new backing-interval claim.
- Index1,pointer0x213dec8:`Auc_Tip_2.tex`. Logical string identity only;no new backing-interval claim.
- Index2,pointer0x213decc:`AuctionMain.sbn`. Logical string identity only;no new backing-interval claim.
- Index3,pointer0x213ded0:`Auc_pointsign.tex`. Logical string identity only;no new backing-interval claim.
- Index4,pointer0x213ded4:`Auc_figure.tex`. Logical string identity only;no new backing-interval claim.
- Index5,pointer0x213ded8:`Auc_bet_timingGauge_bar.tex`. Logical string identity only;no new backing-interval claim.
- Index6,pointer0x213dedc:`Auc_nextpoint_indication.tex`. Logical string identity only;no new backing-interval claim.
- Index7,pointer0x213dee0:`Auc_nextpoint_indication_2.tex`. Logical string identity only;no new backing-interval claim.

Original path formats:
- gAuctionLocalizedResourcePathFmt:`auction/%s/%s`;logical bytes only.
- gAuctionSharedResourcePathFmt:`auction/%s`;logical bytes only.

## Bidder values,ordering and input

Existing Auction_IsBidderSlotActive/GetBidderSlotValue and the actual initializer establish six bidder records,four pointer-backed slot values,per-slot flags and slot-selection words. ResetBidderSlotSelections writes sentinel4 to all six. InitializeBidderSlots clears six records before filling active bidders from live byte arrays. SnapshotBidderSlotValues copies four bytes into the paired snapshot fields;HaveBidderSlotValuesChanged compares exactly those four pairs in order. No save-file persistence or game-money/category meaning is assigned.

WriteBidderSlotTilemap formats those four byte values through the proved two-digit helper and fills remaining entries up to six rows using the original blank tile block. WriteFourTileGlyph emits tiles300+tile*4 through+3 with supplied palette bits in a2-by2 footprint. QueueMainTilemaps queues the actual primary buffers at48/70 for subBG0/2:the callee forwards kinds18/1a,stored offset,data and size. No transfer-completion wait is inferred.

The order table contains signed-byte bidder IDs and word values. Both builders start from the existing base byte plus16 nonzero entry markers and sort descending. The random-tie version preserves exact preferred-ID and ID20 priority branches before its conditional random-bit fallback;it does not promise uniform or independent tie selection. The slot-tie version resolves equal values using each bidder last active slot,converting sentinel4 to-1 only for comparison. Both preserve the opaque9f0 option that removes ID20 during compaction and appends it with value0. No category or policy meaning is assigned to that ID or option.

FindBidderOrderIndex returns count on no match. FindBidderOrderTieStart returns the start of the current contiguous equal-value run for a matching ID,or-1. It does not invent a scoring or global-rank formula. SwapBidderOrderEntries copies only ID and value fields,retaining record padding.

SelectBidderSlot changes bidder0 selection only for an existing slot pointer,using its nonzero value or sentinel4 and actual change sounds. HandleBidderSlotInput receives actual pressed and held masks from Auction_Main,including touch-synthesized input. It preserves priority1->2,2->1,400->3,800->0 and the special100->sentinel4 edge condition. Existing current/limit gate meanings remain unassigned. RegisterInputHitRects adds six original16-byte descriptors and registers the same collection already consumed by the named unregister helper. Final argument4 remains uninterpreted.

## Message,icon and colored-quad operations

InitializeMessageIds writes the fixed seven message IDs consumed by actual windows,under the original opaque predicate. ShowChoiceMessage compares actual current/default choice indices after state7 and closes/destroys the object. ShowChoiceMessageWithDescription preserves initial pad/touch activation,second-window message updates,raw state3/5/7/9/10/11 tests,default-choice restriction and retry loop. No yes/no or gameplay-confirmation interpretation is assigned. DestroyListedUiObjects destroys the stored IDs by address and resets count,without guessing a widget category.

LoadItemIconAndGetBankIndex treats its nonzero input as an actual item ID,gets ItemIcon_GetBankIndex and polls the existing icon CPU/VRAM upload state machine for slot0,returning bank index. Item0 returns-1. ReleaseItemIcon uses that bank index solely as a nonnegative gate;original code supplies literal0 to the release helper. It does not free a bank selected by that input.

LoadItemIconTileGraphics keeps the original configuration predicate and item-table lookups. It polls each icon read,stores returned palette index+13,passes16-by16 data through the existing conversion helper,copies exactly200 bytes into the actual character buffer+6000,and frees staging. Original loop permits up to five80-byte conversion destinations despite a200-byte allocation and200-byte final copy. No larger allocation,zero-fill,capacity repair or valid-input-count assumption is introduced.

DrawColoredQuad writes actual GX color/vertex ports four times with caller arrays,sets the existing polygon/texture/matrix state,ends the quad and pops the matrix. Main renderer primary bodies use the same ports through G3_Color/G3_Vtx implementations. Coordinates are narrowed to signed16 before packing,vertex Z is0 and translation uses negative input. The task uses literal corners0/256 and0/192 at depth300 and yields1 forever. No pixel,fx32 or global camera-domain claim is inferred from those dimensions. The exact raw state words are preserved.

## Bidder animation requests and context lifecycle

ResetBidderSpriteStates clears IDs,state bytes and saved context handles without releasing them. CreateBidderSpriteContexts resets records,creates contexts for bidders1..count-1 using the actual resource lookups,positions them,queues initial animations and waits for command queues to empty. Special ID20 resource paths remain numeric. WaitAndReleaseBidderSpriteContexts waits on that exact queue predicate,then calls reference-counted release and clears handles. Queue-empty is not called animation finished.

ProcessBidderAnimationRequestsTask queues a new requested ID only when a nonzero context differs from current ID. UpdateBidderAnimationRequests preserves exact signed current/previous comparisons and literal requested IDs0/19/4. ConfigureBidderAnimationRequest preserves all slot-to-ID mappings,the slot3 extra arithmetic,override marker and companion byte/word stores without naming unknown policy or game-value meanings.

Actual command forwarding remains r0=context,r1=animation ID,r2=direction,r3=flagA and fifth entry[sp]=flagB. No original flag or incomplete prototype is repaired. Existing sprite-context returns and hidden blink-pointer conventions remain unchanged;these names identify concrete operations rather than changing their C types.

## Original callback registrations

| Original pointer word | Proposed task/helper | Actual API consumer |
|---|---|---|
| 0x21377f8 | Auction_UpdateScriptAndBlinkSprites | Task_SetPostCallback in actual Auction initializer |
| 0x2138f38 | Auction_DrawColoredQuadTask | Task_Create in the actual message/animation coordinator |
| 0x213dc2c | Auction_ProcessBidderAnimationRequestsTask | Task_Create in Auction_Main |

## Per-owner proof and ABI

### Auction_WriteBidderSlotTilemap

`func_ov004_02134064`: Write four actual bidder-slot byte values as two-digit tile numbers for each active bidder,then fill remaining entries up to six rows with the saved two-row blank tile block.

ABI/storage: No arguments;gAuction first graphics pointer supplies u16 tilemap. Fixed columns18/21/24/27,row stride2,base2d0 and fallback tile reads remain exact;no GPU queueing claimed.

### Auction_ResetBidderSlotSelections

`func_ov004_02134814`: Set all six per-bidder slot-selection words to sentinel4;actual input and bid-processing callers consume this array.

ABI/storage: No arguments;writes exactly six words at runtime+68. Sentinel4 is retained;no reset of bidder resources or values.

### Auction_InitializeMessageIds

`func_ov004_02134844`: Initialize seven stored message IDs to the actual fixed abxx sequences selected by existing predicate;message-window callers consume these IDs.

ABI/storage: r0 selector forwarded to020e8a70;predicate/category meaning remains unassigned. Shared abea and both exact six-ID sequences retained.

### Auction_UpdateScriptAndBlinkSprites

`func_ov004_0213659c`: Resume saved ScriptVm;when resume returns0,destroy VM,free the program returned by the destructor,clear saved VM handle;then update blink sprites.

ABI/storage: r0 task is saved and forwarded as extra unused input to blink updater. Original BL0203a800 returns program in r0 straight into Mem_Free at021365d8 despite void/zero-argument C externs;no double-free of VM is inferred.

### Auction_StartResourceRead

`func_ov004_021369a4`: Format actual Auction resource filename using localized path only for IDs6/7,open file,allocate heap6 buffer,start asynchronous read and return buffer while storing handle and optional nonzero size.

ABI/storage: r0 resource index,r1 outHandle,r2 outSize;r0 buffer result. Original FileEntry_Open r0 remains live through STR into FileEntry_GetSize despite(void) draft. Third allocator literal3 unused;fourth uses size sign;zero size leaves outSize untouched.

### Auction_InitializeBidderSlots

`func_ov004_02136ad8`: Clear six bidder active markers and four slot flags each;initialize active bidders with ID,selection4,zero base counter and four pointers into live slot-value bytes.

ABI/storage: No arguments;current actual bidder-count helper limits initialization after six-record clear. Source record stride118 and pointer/value ordering retained;no guessed bidder categories.

### Auction_SnapshotBidderSlotValues

`func_ov004_02136bf0`: Copy four live slot-value bytes into their four snapshot bytes for every active bidder;the paired comparison reads these exact source/snapshot arrays.

ABI/storage: No arguments;volatile byte accesses and8-byte row stride retained. No save-file persistence or whole-record copy claimed.

### Auction_HaveBidderSlotValuesChanged

`func_ov004_02136c70`: Compare the four snapshot/live slot-value bytes per active bidder;return1 immediately on first mismatch,otherwise0.

ABI/storage: No arguments;r0 Boolean. Comparison order and count bound remain exact;does not refresh snapshot.

### Auction_WriteFourTileGlyph

`func_ov004_02136d24`: Write a2-by2 u16 tilemap glyph from four consecutive tiles beginning300+tile*4,ORing supplied palette index shifted12.

ABI/storage: r0 tilemap,r1 x,r2 y,r3 tile index,fifth stack palette. Row stride32,unchecked signed arithmetic and u16 stores retained;no bounds check or asset category inferred.

### Auction_FindBidderOrderIndex

`func_ov004_02137ca4`: Search existing8-byte bidder-order records for signed-byte bidder ID and return its index,or active-bidder count on no match.

ABI/storage: r0 bidder ID;r0 index;no-match result is actual count,not-1. The order table is rebuilt by the two proved sort helpers.

### Auction_FindBidderOrderTieStart

`func_ov004_02137cec`: Scan bidder-order records,remember each start where stored values change,and return the current equal-value run start for the requested signed-byte bidder ID;return-1 if absent.

ABI/storage: r0 bidder ID;r0 run-start index. Equality is only adjacent stored values;no competition-score category or global rank formula inferred.

### Auction_SwapBidderOrderEntries

`func_ov004_02137d58`: Swap exactly the signed-byte bidder IDs and word values of two existing bidder-order records,retaining their padding.

ABI/storage: r0 record array,r1 first index,r2 second index. Source signed-byte/word view and field-copy order remain exact;not a generic full8-byte memcpy.

### Auction_BuildBidderOrderWithRandomTies

`func_ov004_02137d90`: Rebuild six bidder-order entries from base byte plus16 nonzero entry markers,sort descending by value with actual ID-priority rules and random-bit fallback on remaining ties;optionally move ID20 to final position with value0.

ABI/storage: No arguments;count helper bounds active rows. Preferred/special IDs and runtime9f0 option stay numeric/unclassified;random ties are not claimed uniform or independent. All conditional Rand calls and table compaction retained.

### Auction_BuildBidderOrderWithSlotTies

`func_ov004_02137fec`: Rebuild bidder order from base byte plus16 nonzero entry markers,sort descending and break equal values by each bidder last active slot;optionally move ID20 to final position with value0.

ABI/storage: No arguments;last-slot sentinel4 converts to-1 only for comparison. Runtime9f0 policy and ID20 category remain unassigned;sorting/compaction quirks retained.

### Auction_DestroyListedUiObjects

`func_ov004_02138768`: Destroy each object ID in the actual Auction UI-object list using its stored count,then reset that count to0.

ABI/storage: No arguments;Obj_DestroyById receives address of stored ID. List count and destruction order remain unchecked;no widget category assigned.

### Auction_ShowChoiceMessageWithDescription

`func_ov004_021387ac`: After pad/touch activation,create choice and description windows;update description when choice changes,wait through close states,destroy both and retry on state9;return whether final choice differs from default.

ABI/storage: r0 task,r1 message ID,r2 window positioning value. Config flag/default-choice restrictions,state numbers and description message pair remain exact;no yes/no or gameplay-confirmation meaning inferred.

### Auction_ShowChoiceMessage

`func_ov004_02138ad0`: Create/open message window,wait for state7,compare chosen index with actual default index,close/destroy and return whether they differ.

ABI/storage: r0 task,r1 message selector truncatedu16,r2 descriptor value;return Boolean. Exact window flags and task yield1 retained;no yes/no or unconditional success claim.

### Auction_DrawColoredQuad

`func_ov004_02138bbc`: Configure actual geometry engine state and emit four color/vertex pairs as one quad using caller x/y/color arrays,translated by negative depth;end primitive and restore matrix stack.

ABI/storage: r0 existing coordinate/color record,r1 depth operand. Low signed16 coordinate narrowing,packed XY word,zero Z,raw GX state words and matrix operations remain exact;no fixed-point/pixel domain beyond actual register operations inferred.

### Auction_DrawColoredQuadTask

`func_ov004_02138c80`: Repeatedly draw the fixed four-corner colored quad through the proved geometry helper at depth300 and yield1 forever.

ABI/storage: r0 task;caller Task_Create at02138cfc registers this body. Coordinates0/256 and0/192 and exact two color words retained;no frame-rate or global camera claim.

### Auction_CreateBidderSpriteContexts

`func_ov004_02138f3c`: Reset bidder sprite records,create sprite contexts for bidders1 through count-1 using actual unit/resource lookup paths,position them,queue initial animation and wait until their command queues are empty.

ABI/storage: r0 task,r1 overwritten before use. Four-argument position setter and five-argument animation command retain actual forwarding;special ID20 lookup stays numeric. Queue-empty does not mean animation finished.

### Auction_QueueMainTilemaps

`func_ov004_02139164`: Queue the two actual primary graphics tilemap buffers for subBG0 and subBG2 through the screen-transfer helper.

ABI/storage: No arguments;helper02102670 sends transfer kinds18/1a with stored data/bytecount/offset. Original offset-1->0 normalization remains callee behavior;no wait for GPU completion.

### Auction_LoadItemIconAndGetBankIndex

`func_ov004_021392c0`: For nonzero item ID,obtain its actual ItemIcon bank index and poll the item-icon load/upload state machine for slot0 with task yields;return bank index,or-1 for item0.

ABI/storage: r0 task,r1 item ID;r0 bank index. The bank index is not a resource handle;global icon-loader state and actual slot0 are preserved.

### Auction_ReleaseItemIcon

`func_ov004_02139314`: If supplied prior bank index is nonnegative,release actual item-icon slot0 CPU/VRAM buffers and conditional palette ownership through the existing release helper.

ABI/storage: r0 prior bank index is only a gate;original setsr0=0 before calling release. No indexed bank free from that input is inferred.

### Auction_ResetBidderSpriteStates

`func_ov004_02139fd8`: Clear each active bidder sprite record animation IDs,state bytes and context handle while preserving its padding.

ABI/storage: No arguments;does not release existing contexts. Exact12-byte stride,count bound and five field stores retained.

### Auction_WaitAndReleaseBidderSpriteContexts

`func_ov004_0213a1e0`: Count nonzero bidder sprite handles,wait until each corresponding command queue is empty,release every nonzero context and clear its handle.

ABI/storage: r0 task;queue-empty and reference-counted context release retain actual meanings. No forced full animation completion or reference-count reset;record IDs/state bytes stay untouched.

### Auction_ProcessBidderAnimationRequestsTask

`func_ov004_0213a2c4`: Loop over active bidder sprite records;when a nonzero context has a changed requested animation ID,copy it to current ID and queue that animation,then yield1 forever.

ABI/storage: r0 task;actual command direction2,flagA0 and fifth-stack flagB1 retained. This queues requested animation rather than directly advancing sprite frames.

### Auction_UpdateBidderAnimationRequests

`func_ov004_0213a5d0`: Set requested bidder animation IDs from exact signed current/previous value comparisons,and copy current value into previous after selection.

ABI/storage: No arguments;requested IDs0/19/4 retain literal mapping. Values are not assigned scores or bid categories;order including index increment before final comparison remains exact.

### Auction_ConfigureBidderAnimationRequest

`func_ov004_0213aad0`: Map selected bidder slot to the actual requested animation ID,then reset/update associated raw byte/word fields and clear its one-shot marker.

ABI/storage: r0 bidder index. Slot3 extra computations,slot4/5 mapping,override marker and companion words remain exact and semantically unclassified;no gameplay policy label inferred.

### Auction_SelectBidderSlot

`func_ov004_0213d0c0`: For an existing bidder0 slot-value pointer,select supplied index when its byte is nonzero or sentinel4 otherwise;play actual change sound only when selection changes.

ABI/storage: r0 slot index;null slot pointer returns. Input is unchecked;no claim of generic selection across all bidders or guessed action category.

### Auction_HandleBidderSlotInput

`func_ov004_0213d128`: While the existing current/limit gate permits,combine actual pressed/held input masks and select slots in exact priority order;special100 input selects sentinel4 under the original edge condition.

ABI/storage: r0 pressed mask,r1 held mask from Auction_Main,including touch-synthesized masks. Raw bit-to-slot mapping and sounds retained;gate field/gameplay meanings remain unassigned.

### Auction_RegisterInputHitRects

`func_ov004_0213d1d0`: Initialize Auction input hit-rectangle collection,add six exact16-byte records from the original bounded table with final argument4,and register the collection.

ABI/storage: No arguments;matching UnregisterInputHitRects consumes same collection. Final4 shape/flag meaning is not guessed;original stack table copy and add order retained.

### Auction_LoadItemIconTileGraphics

`func_ov004_0213dc64`: For the actual configuration predicate,load each configured item icon in up to five entries with polling,record returned palette index+13,convert16-by16 icon data and copy the full200-byte staging buffer into the actual character buffer at+6000;free staging.

ABI/storage: r0 task,r1 configuration index. Allocation heap6,third3 unused,fourth1 fixed+32;no promised zero-fill or capacity repair. Loop permits five80-byte writes into200-byte allocation,whereas final copy is exactly200;original behavior retained without inferring valid-input capacity.

### gAuctionChoiceDescriptionMessageIds

`data_ov004_0213dd88`: Whole exact4-byte constu16[2] message-ID pair ac44/ac45:original ShowChoiceMessageWithDescription loads both halfwords and selects them for the second window when the choice changes;next configured symbol is exactly+4,with no trailing bytes.

ABI/storage: Data,not a function;actual two-u16 accesses and module-qualified original pointer establish complete4-byte owner. No padding,interior alias,resource text or whole adjacent rectangle-table ownership claim.

## Verification and review inputs

All **184** selected-function relocation words are checked against original ov004 bytes,including decoded ARM branch destinations and exact literal targets. All **85** qualified incoming function references and the sole data reference are checked after scanning all21 modules. No ambiguous shared-address reference is used as proof. Each selected function has one complete registered C range with matching original address/size and no active assembly shadow. No overlapping function symbol is present;all configured symbols are included in envelope/data-bound checks.

Registry,all **85** recursive accepted queue/verified files,full **2515-row** canonical history and projected source/object paths are checked,including active GameUnresolved01 main classifiers. No old/final-name collision,casefold collision or previous-drop resolution exists. Frozen input snapshots,source move plan,module images,relocations,bounds and query lists are recorded in `_validation.json`. Each raw image equals its original extraction. Relocation targets select module identity explicitly despite shared overlay load addresses.

`_disasm.txt` contains all32 original selected bodies. `_supporting_disasm.txt` contains30 actual primary model/caller bodies. `_callback_resource_abi.json` records15 exact critical ABI words,complete support words,three callback registrations,actual resource identities,the bounded data pair and hit-rectangle extent deferral. Required match.py brief outputs and their historical references were saved in `_briefs.txt`;these are read-only context,not a new compile or match claim.

`python3 tools/rename.py check build/research/names/naming-pass1/overlay_extra_02_out.tsv` must report33 valid,0 refused before application. Final current/immutable source/config hashes,all original ROM words and namespace exclusions are rechecked by `_verify.py`. All original discovery snapshots and the pre-global-addition32-row stage are preserved. No original report,ledger row,production source,type or configuration is rewritten.

## Auction independent report

# OverlayExtra02 independent review: PASS for reviewed TSV

Approve all32 Auction functions and the exact four-byte message-ID pair at baseline `923799fd729ce7296cc191a1d626724b4b39229b`. There are no name changes, source changes, dropped proposals, prior-drop resolutions or remaining blockers. **Use `overlay_extra_02_reviewed.tsv` with the prominent `_independent_erratum.md`.** The frozen author package remains historical and byte-exact; nine research reason columns are corrected without changing any of the33 kind/old/new/action tuples or their order.

Reviewed TSV SHA256 is `89fd90acf52fb2a23fdb7542fbbe8cfb5ff3d5335939a69c4f00ee3f13b777c8`; original TSV is `bb30d31ac5ecaf7eeed4062230df31433039e4c6c1c5a16b48f7769924739322`. Original evidence, validation, inventory and metadata hashes match the coordinator's frozen values. The actual author report is named `overlay_extra_02_evidence.md` in final metadata; it is preserved, not silently rewritten. Per-row independent decisions are24 approve,9 reason-only fix,0 drop; every proposed name is approved.

Read all32 registered C bodies (1,258 source lines), their actual caller contexts and relevant support contracts. Names reflect actual Auction state, filenames, callback registrations, bidder byte/pointer records, numeric sort/input operations, message windows, icon transfers and sprite command queues. No overlay-number-based domain inference, gameplay category, uniform randomness, valid-input bound or repaired behavior is introduced.

The two substantive evidence clarifications are:

- Icon staging allocates and finally copies`0x200` bytes (512), with`0x80`-byte (128) conversion destinations/strides and target offset`0x6000`. The actual nested converter and four-byte row-copy helper cover exactly128 bytes per16x16 conversion. Five nonzero loop entries can span640 bytes versus512 allocated/copied. This original quirk is preserved; no valid-entry-count or reachability assumption, capacity repair or diagnosis is made. The erratum also distinguishes glyph base`0x300`, special bidder ID`0x20`, animation`0x19`, input masks`0x100/400/800`, and decimal quad depth300 (`0x12c`).
- The window comparison helper reads object+`0x31b`. The actual text setup passes object+`0x274` to the parser; control8 argument1 marks the entry at relative+`0xa7`, the same absolute byte. This supports **stored comparison-choice index**, without establishing initial/default selection, yes/no, confirm/cancel or gameplay policy. Both affected reasons are narrowed. All22 affected historical policy-language occurrences, including copied ABI/candidate/generator/pre-global text, are indexed and superseded by the erratum. No original is altered.

The actual original ABI checks preserve ScriptVm_Destroy's saved program return after freeing the VM, then the caller's immediate free of that program. FileEntry_Open's physicalr0 survives the store into the underdeclared GetSize call; zero size leaves the optional size output untouched. The allocator's third operand remains unused; the fourth chooses signed32-byte direction. Icon release uses incoming bank index only as a gate and passes literal slot0. Sprite queue flags remainr3 plus fifth stack argument; reference-counted context release and queue-empty predicates do not become animation-finished claims. Raw quad coordinates are narrowed/packed exactly, with negative depth translation and no pixel/fixed-point-domain assumption. The primitive1 interpretation is supported by the [primary Nitro GX header](https://raw.githubusercontent.com/pret/pokeheartgold/master/lib/include/nitro/gx/g3.h), whose enum defines QUADS=1, and actual registered renderer port operations.

The global is fully proved: ov004 `[0x0213dd88,0x0213dd8c)`, exactly two u16 values`0xac44/0xac45`. The original owner copies both elements with LDRH instructions at`021387c4/c8`; dynamic choice changes consume them for the second description window. No bounds repair or universal valid-index guarantee is added. Full named+anonymous all-kind bounds show one symbol at the start, no interior/same-address alias, no tail, and no interior reference. Across all21 module namespaces the sole qualified reference is ov004 literal`02138acc`. The adjacent rectangle interval remains116 bytes with96 read and20 unclassified; it remains unnamed. The initial32-function partition and pre-global copies are intact; only the additive bounded-global amendment adds this33rd decision.

The independent verifier imports no author generator or validator. It rechecks316 immutable/current C snapshots and67 immutable/current config/registry/history/header inputs. All21 original module images match the frozen hashes and current corresponding images; overlay bases are checked against the extracted table. All32 owners are complete registered ov004 ARM C extents with no assembly shadow or interior symbol. Fresh original decoding verifies184 contained references,85 qualified incoming function references and the sole data reference. All30 registered support envelopes match every recorded original word; all15 critical ABI words, three callback pointers, eight resource filename pointers/strings and both path formats are checked independently. Two additional primary text-parser/reset models are independently preserved and hashed for the comparison-index clarification.

All2515 canonical rows (including drops),2706 registry mappings and85 frozen accepted queue tables are checked. The broader recursive scan also checks81 immutable Curve namespace queue copies plus the canonical ledger,167 inputs total, without weakening collision checks. Proposed identifiers, source/header tokens and projected casefold source/directory/sidecar/object paths are clear. GameUnresolved13 and Curve27 selected owners are disjoint; all32 required briefs report registered score0. Eight explicit unresolved leads remain outside this accepted TSV.

Fresh pyenv Python3.14.4 and Apple Python3.9.6 runs pass with identical proof structures except dynamically observed executable/resolved-path/version provenance. Reports, correction diff, reasons, source models and proof hashes are bound in the independent verdict. No production edit, Git operation, configuration adoption or build was performed. The coordinator owns source application, matching checks and the next ROM gate.

## Landed identifier impact: positive audit, no code correction

A separate lexical search covered all7,640 current production source/header files and all140 durable or recursively preserved scoped maps. It found151 actual identifier occurrences containing default/initial,18 distinct identifiers. All five unique matching mapped bindings are unrelated: ItemSelect_CreateWindow.initialState (field and parameter), SDK ROM defaultDmaNo (field and parameter), and the sound defaultSequencePlayer local. ItemSelect's initialState is the actual opaque incoming0x88-byte initialization block copied into parent+0x86 (or cleared), not the message-window comparison byte or a default-selection promise. The other two belong to independent FS/sound objects. Initializer flags, runtime startup APIs and initial-loop labels likewise do not name this comparison marker.

All seven direct func_02053d0c call sites in five files were inspected. None of those files contains a default/initial-named identifier; the producer/getter/reset/setup definitions retain opaque fields. Prior Auction28 scoped maps have **zero** default/initial target bindings. The raw text searches and identifier-column/lexical inventory are preserved in `_independent_production_*` artifacts, with dynamically repeated Python3.14.4/3.9.6 proofs. There is no confirmed already-landed identifier/field affected by this narrowed meaning, no source patch is required, and no deferred corrective code work is being silently left behind. The correction applies to the nine new reason rows and the historical research prose/contracts enumerated above.

## Subsequent exact Curve27 composition

After the baseline review, the coordinator applied only the separately reviewed Curve27/92-binding patch, leaving HEAD923799fd, all global namespaces, registry/history and these33 proposals unchanged. The independent compatibility replay proves exactly27 expected base-to-proposed source hash changes across the7,640-file inventory, zero intersection with the316 OverlayExtra02 models, all67 namespace inputs unchanged and all140 scoped-map hashes unchanged. A fresh complete lexical replay has exactly the same151 default/initial identifier occurrences and the same positive no-production-correction result. Baseline author and independent proof files remain intact; the additive `_independent_curve_compatibility*.json` artifacts record this stage on both runtimes. This is not a source edit by the reviewer.

## Auction preserved follow-up leads

```tsv
func	func_ov004_021381f0		drop	Callback initializes layout0 and rectangle/priority/show state on event1,but actual widget role is unproved. Do not assign title/background/category solely from layout number.
func	func_ov004_02138288		drop	Layout1 callback updates list entries from opaque predicates and membership-dependent palette selectors. Preserve actual operations as leads;no clan/eligibility/category label without primary model proof.
func	func_ov004_0213864c		drop	Layout4 callback toggles child fields and refreshes selected-message text;whole widget/context meaning remains unproved.
func	func_ov004_02136a60		drop	Builds a texture descriptor and binds additional data through020a4120/020a3828,but exact serialized header/field contracts and palette-mode input are not established in this pass.
func	func_ov004_02138cfc		drop	Coordinates windows,render task,sorting and animation sequence;whole policy/context interpretation not proved. Direct bounded operations are named separately.
func	func_ov004_0213cd34		drop	Clears bidder base counter,four flags and16 structured entries;the broader entry lifecycle/category remains unproved. No guessed coin/token/point effect name.
data	data_ov004_0213dd8c		drop	Actual input registration copies96 bytes for six16-byte hit rectangles,but configured interval ends0213de00 at116 bytes;20 trailing bytes remain unclassified. No whole116-byte table ownership claim.
data	data_ov004_0213e0c0		drop	Previously deferred sprite-system pointer still proves only4 bytes inside8-byte configured interval;no new stronger tail evidence or prior-drop resolution.
```

## Effect-curve scoped bindings

Exact author records: [map](efx_curve_locals_02_map.tsv), [evidence](efx_curve_locals_02_evidence.md). Patch SHA256 fb1b2cf78549a354f413fc66861035c5b452e177bbd561745e784cd833232cbb;27 productive owners,92 bindings,325 identifier edits. The independent approval follows verbatim.

# Independent EfxCurveLocals02 review — PASS

Approve exactly the frozen 27-owner patch, SHA256 `fb1b2cf78549a354f413fc66861035c5b452e177bbd561745e784cd833232cbb`. All 92 bindings are approved; zero fixes, drops, no-op owners or blockers. Review applies to NAMING HEAD `923799fd729ce7296cc191a1d626724b4b39229b` and its exact current bytes. This is an independent review of Sound01's scope, separate from this reviewer's Game13 research.

The review reads all 27 proposed bodies and the relevant registered callers, constructors, initializers, evaluators, relocation implementations and primary math. Fresh independent scripts consume raw base/proposed sources, the map and current config; they never import or execute the author's validators. The author-supplied proof files are frozen inputs, not the basis of this verdict.

| Independent check | Result |
|---|---|
| Artifact inventory | All 354 files match inventory SHA256 `53266c30edbfa3a568bd31327a46f3d18281cc126f9f51f042cc6231a1892a3f` |
| Snapshot/current equality | All 81 source/header models and 197 namespace/history inputs match |
| Scope eligibility | Exact initial 27 partition; all 23 normalized prior maps disjoint; Game13 and Overlay33 disjoint |
| Strict patch and lexical inverse | All 27 hunks reconstruct exact proposed bytes; all other tokens, comments, whitespace, macros and literals identical |
| Declaration identity | 92 distinct bindings: 61 parameters, 20 fields, 11 locals; all 325 edited tokens resolve to those exact declarations |
| Complete AST references | All 1,455 DeclRefExpr/MemberExpr occurrences retain targets and types; declaration names, types and order checked |
| Control and calls | Full AST shape/operator/type equality; all 185 call expressions retain target bindings, arity and callee/result types |
| ARM layouts | All 27 base/proposed layout pairs identical after selected field-name normalization |
| Macro bindings | All 294 spelling/expansion/declaration/type records equal: 168 position-core, 126 matrix-core; zero selected macro edits |
| Primary ROM | All 27 complete ARM envelopes, all 80 registered source models, 212 outgoing and 51 incoming relocations checked with exact source/target modules |
| Compatibility and provenance | Independent mechanical review runs under Python 3.14.4 and system 3.9.6 with identical results; ROM proof also passes under 3.9.6; actual interpreter and Clang paths, binary hashes, versions and script hashes recorded |

Every relevant registered envelope was checked against symbol bounds and original module bytes. The unchanged Thumb support model MTX_Scale44_ has a two-byte section-alignment tail beyond its 0x1e symbol; the proof retains that distinction. Every selected main ARM owner has an exact symbol/registered-section endpoint. All 9,945 named and anonymous module symbols participate in the bound lookup; no overlay-address union is used.

## Semantic decisions

All six relocation parameters follow actual pointer-table additions and complete current path callers. Fixed 0x80/0xac/0x84 return advances, extra storage and descriptor selectors retain their exact spelling/types/expressions. There is no added tail or global ownership claim.

The 19 control-generator bindings are supported by both three- and four-point callers and actual ov000 math. The endpoint difference is scaled by the first scalar curve and added to the starting point. Primary subtraction, rounded Fx12 scaling, cross products, normalization and matrix point application establish `axisWeight`, `basisMatrix`, endpoint and output roles. The second scalar value multiplies both plane components of a paired periodic lookup, so `radius` describes a signed radial multiplier, without assuming a nonnegative distance or a physical unit. The third channel's `angle` is masked and shifted into that lookup; no degree/radian/time label is introduced. Mixed `v40`/`v50` representations remain unchanged.

The exact 0x4000-byte indexed ROM window at 0x02114774 contains 4,096 signed pairs. Independently recomputed cardinal values are (0,4096), (4096,0), (0,-4096), (-4096,0); every pair satisfies quarter-turn, half-turn and reflection identities. Maximum squared-norm error from 4096² is 5,043. Window SHA256 is `b40c47b014ca8650c539760fd4c519cabce6f091628566ca0dd22318bb2c5b7a`. The window supports the local mathematical roles; it does not establish the complete owner of this configured data symbol or its interior aliases. VEC_Normalize's actual sum-of-squares, reciprocal/square-root hardware operations and component scaling were additionally read directly; its current hash is recorded.

The 12 dispatcher bindings and 42 adapter bindings follow actual output consumers, rather than the informal core labels. EfxTransform_BuildMatrices physically passes its 64-byte orientation matrix at sp+4 to the two matrix dispatchers and a separate 16-byte V at sp+0x44 to the two point dispatchers. The other point-dispatch consumer, 0202c0e8, supplies a 16-byte buffer and adds its vector result. Every dispatcher retains r1 while selecting a raw resource-kind leg. All 16 adapters' nine original ARM words independently prove runtime forwarding, resource+e0 access, exact descriptor/state additions, output r1 -> r3 and literal BX tail targets. Unknown modes and unchanged void/status/integer-pointer placeholders receive no new contract.

The 13 core bindings are supported by EfxTransform_Create, UpdateCurves, Curve_InitAttachedPositionState, the dispatcher consumers and actual core uses. In particular, the constructor stores resource/context index, the updater computes positionWhole by a right shift of 12 and resource adjustment, and the state initializer clears the cache-valid bit. Raw actor/unit/map selectors, cached words, mixed temporaries and coordinate conversions remain unnamed.

Both calls to Curve_EvaluateVector use a distinct hidden **16-byte return buffer**: r0 points to sp+0x5c or sp+0x10c; r1 is the descriptor and r2 is whole progress. Both cores separately save their incoming r3 destination. This vector return is never interpreted as a whole matrix. The matrix core's `attachmentMatrix` instead names the separate, existing 64-byte Mt prefix that its actual branches copy, concatenate or clear. Matrix caller destinations are independently 64-byte consumer storage. No type, source prototype, missing argument, fourth-vector-component behavior or partial-write path is repaired. Names describe addresses/roles, not guaranteed writes on every selector path.

## Exact scope and preserved limits

Unknown flags, numeric attachment modes, signed angle bytes, the original 0xffff/360 conversions, volatile reads, empty-bound temporaries, partial outputs and cache-valid stores outside some map guards are retained. MINIT/TAIL/FIN/ADD definitions are byte-identical. Macro-bound m/out/loc declarations remain unchanged; every macro reference retains its spelling position, expansion position, declaration target and both expression/target types. The 294 macro records are part of the complete 1,455-reference graph, not additional edits.

The verdict lists all 92 binding decisions and all 27 owners with exact base/proposed hashes. The proofs preserve complete reference and declaration graphs, lexical edit offsets, layout hashes, macro records, original module envelopes, all incoming/outgoing relocations, physical ABI words and numerical invariants. The additional review scripts and Python 3.9 receipt make the independent checks reproducible.

No production source, config, docs, Git state, compiled object, build output or runtime state was changed. Clang was used only for syntax/AST/layout inspection. The integrator retains exact patch application, function MATCH checks and the original-ROM gate.

## Effect-curve preserved follow-up leads

```tsv
field	Curve_EvaluateAttachedPositionCore::M.p0/p1		drop	Whole-word meanings at state+0x40/+0x44 remain unproved; another view initializes a low-halfword key and a sentinel, but upper bytes and further contracts stay opaque.
field	Curve_EvaluateAttachedPositionCore::G/A selectors		drop	Actor/map/view cases and raw type/sub/flags remain only partially classified. Preserve original cache guards, empty bounds and partial output behavior; no gameplay-category labels.
field	func_0202ac50::G/P flags and angles		drop	Rotation/reflection branches use unknown flags and existing0xffff/360 conversion. Leave labels, signed angle bytes, volatile reads and mixed-unit temporaries unchanged.
field	func_020283a0::v40/v50		drop	These temporaries change among endpoint differences,basis vectors,center positions and outputs; retain original names rather than imply one fixed representation.
data	data_02114774		drop	Bounded0x4000 ROM read window is proved paired trig data, but configured interior aliases and complete owner extent are not resolved; no whole-global name proposed.
field	attachment dispatcher::mode		drop	Raw descriptor+0x9e selector dispatch and exact adapter offsets are proved; complete mode/flag contracts beyond these operations remain unknown.
```

## Root validation stage

All27 owner checks print MATCH;all72 required pre-edit briefs pass. Combined rename application reports46 valid,zero refused,110 rewritten files and45 source moves. Ledger retains its exact2515-row prefix plus46 reviewed rows;all2474 accepted-old/new IDs remain unique,87 historical drops and83 unresolved IDs are unchanged. No historical-drop resolution is included. Selftests pass in both observed Python3.9 runs (session15560 exited0). Final whole-tree/durable review and the original-ROM gate remain required before landing.

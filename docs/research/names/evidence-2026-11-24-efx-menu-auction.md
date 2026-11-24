# EFX, menu and Auction naming evidence

Twentieth checkpoint: 80 function names and 408 scoped bindings across 76 functions (EFX 191; menu 217). Changes preserve types, layouts, declarations, expressions, control flow and original ABI quirks. No prior canonical drop is resolved; the original 2345 decision rows remain byte-identical.

## Main menu, graphics and ItemInfo helpers

# Game extra 05: supporting ItemInfo and shared menu graphics

Read-only discovery: 47 function proposals; no globals or production edits. Five-column decisions are in `game_extra_05_out.tsv`; 11 explicit unresolved leads remain in `game_extra_05_unresolved.tsv`. Names describe observed operations without assigning unknown category/flag meanings.

## Scan and verification

Known: the prior Game04 owner/layout and corrected evidence establish ItemInfo unit/item views, separate stat comparison storage, detail panel transitions, and ability-detail/list buffers. Actual matched source, callers, callees, original main ROM words and main/overlay-specific relocations were inspected for this pass. The preferred 0210e000..021104a8 range has only 18 completely fresh anonymous functions after exclusions. Parent authorized widening through their direct producers and dependencies.

Assumed initially: earlier graphics helpers might belong solely to ItemInfo. Refuted by actual shop (overlay008), auction (overlay004), overlay006 and other callers. Those functions receive `MenuGraphics` or general `MenuText` operation names. Assumed: neighboring queued/direct palette operations might share destinations. Refuted by original ROM dispatch table: kind 0x1e is sub OBJ palette; kind 0x1f is sub BG palette. Both queue names use the actual dispatch target. Assumed: matched C prototypes are complete. Refuted at three exact calls: item ID in r1 survives into the underdeclared ItemIcon copier; file handles in r0 survive into underdeclared FileEntry_IsDone calls. Names and evidence use original ABI; signatures remain unchanged.

Unresolved: atlas permutation entity, ability category labels, unit property-five category, numeric flags/enums, complete ownership of unnamed resource structures and coordinate storage. None are inferred from adjacency, numeric ranges or partial structure views. Confidence is high for the selected operations; unresolved entity classification is excluded from decisions.

## Stable source composition and preservation

Original discovery is retained unchanged under `game_extra_05_discovery/` with `game_extra_05_discovery_manifest.json`: 469 source files from main checkpoint 0d6e10ab. Final current-source/configuration evidence is independently frozen under `game_extra_05_snapshots/`, sourced from `/Users/jocole/misc-repos/ffta2-decomp-naming` after parent stable notification. The main checkout remains the original discovery root.

Every current source byte is independently reconstructed from its discovery file by (1) exact `item_locals_01_base/` -> exact `item_locals_01_proposed/` bytes for the 13 included scoped owners, and (2) only identifier substitutions and source moves from the 89 accepted rows in `landing19_verified.tsv`. All 469 reconstructed sources equal current naming-tree bytes. Forty-one source dependencies changed; candidate owners are disjoint from the scoped local patch. Original snapshots are never overwritten with translated text. The validation JSON records both hashes, both paths and transforms per source. Final source hashes describe the stable applied namespace at parent-confirmed committed HEAD 15e92cf9; source commit d2d3859b and tools commit f2d48a24 precede its documentation commit.

All named and anonymous symbol boundaries are retained for all module symbol files, all relocations and delinks; each of the 47 functions has its exact ARM byte extent, previous boundary, all symbols within the extent and next boundary in the validation JSON. All 47 have actual registered C files in main. Their consumers in overlays are kept under their own module namespaces. No overlay symbol is identified by an unqualified numeric address.

## Shared subsystem proof

`src/ov008/func_ov008_021389e8.c` initializes the shop's separate palette, character, tilemap and sprite resource owners, begins resources 0x45..0x49, finishes the four format-specific loaders, then uploads BG palette, BG characters, BG screen, OBJ palette and OBJ textures. It loads position section two and runs the shop draw loop. This directly establishes that the earlier pipeline is shared beyond ItemInfo.

`src/ov006/func_ov006_02133e00.c` queues sub BG palette, characters and two tilemaps, then polls each matching source/destination pair until complete, yielding through task+0xc. `src/ov004/func_ov004_021342f0.c` independently uses the same sprite finish/queue/poll pipeline for auction owners. These are separate resource owners and overlay namespaces; no ItemInfo ownership is imposed on their helpers.

Original ROM table `data_0211a18c` is indexed by `src/itcm/func_01ff94dc.c`; it calls each entry with source, destination, byte length. `GraphicsTransferQueue_Submit` records exactly those operands. Direct ROM table decoding establishes:

| Kind | Actual main target |
|---|---|
| 0x14..0x17 | GXS_LoadBG0Char .. GXS_LoadBG3Char |
| 0x18..0x1b | GXS_LoadBG0Scr .. GXS_LoadBG3Scr |
| 0x1e | GXS_LoadOBJPltt |
| 0x1f | GXS_LoadBGPltt |
| 0x22 | GXS_LoadOAM |
| 0x23 | GXS_LoadOBJ |

The GXS palette definitions independently establish destinations 0x05000600 for OBJ and 0x05000400 for BG. The direct and queued operation names reflect these exact destinations. Queue polling names mean absence from the transfer queue, with the original allocator/retention policy preserved; they do not invent completion guarantees beyond that predicate.

`MenuGraphics_BeginResourceLoad` uses original ROM literal `menu/nc_rom/%s/nc.pak`. Resource finish routines copy their actual format headers and payloads. Character data goes to GXS_LoadBGnChar; tilemap data goes to GXS_LoadBGnScr. Sprite parsing rebuilds 16-byte runtime records from 20-byte serialized entries; the renderer consumes those exact records to build gSubOamBuffer using shape, size, position, palette and hardware attributes. Unknown serialized bytes and mode values remain unnamed.

The position loader's original ROM literal is `menu/nc_rom/%s/SubResPos.bin` at 0211e734. The file begins four section lengths; selector zero through three chooses a section by cumulative lengths. It copies exactly that section length into caller storage while yielding through task+0xc. No complete coordinate-array extent or trailing storage owner is proposed.

## ItemInfo producer/consumer proof

Unit/item view tasks call prepare/load helpers with selectors zero/one and retain the established ItemInfo owner. The loader performs separate shared resource reads and graphics uploads. Unit mode loads 20 alternate tilemaps and captures 21 0x68-byte stat rectangles: current BG2 plus those 20 alternatives. Both allocation and release loops compare against 0x15. Each rectangle is thirteen rows of eight bytes. `021104a8` flushes exactly 0x68 bytes and uploads those thirteen rows to the same fixed BG2 region; its caller `ItemInfo_DrawUnitStats` chooses the stat-map index. The names do not assign the individual stat/gauge meanings or invent a twenty-entry array.

Icon allocation uses seven 0x80-byte sub BG character slots, slots zero..five on BG3 and slot six on BG1. Equipment detail text calls the updater with five actual equipment IDs; item-name update passes selected item ID to slot six. The icon updater obtains a 0x80-byte texture and palette index, reorders four 8x8 tiles, uploads them and writes two 2-entry tilemap rows. Zero item ID clears the slot. `0210de50`'s misleading parameter name `flag` is actually the item ID, established by consumers and original r1 ABI; no source change is made here.

`0210e378` fills the complete previously established 0x50-byte detail owner, seeds position (0x180,0x60), invalidates ten text handles and ten u16 cached message IDs. `0210e3e0` destroys/invalidate those pairs and clears all seven icon slots. Reset also zeroes BG3 scroll. The transition updater has hidden/entering/shown/leaving/replacement states and requests redraws; numeric state values are retained. While ability-list view is shown it handles left/right page actions. The content producer rebuilds equipment names and descriptions, selected item ability text, or a six-entry unit ability page. It owns allocations at ItemInfo+0x24 (8-byte list entries), +0x10 (ability-state pointers), +0x18 (progress values). These are separate from inline stat comparison storage at 021326d4.

`0210fa20` handles detail frame/ability decorations/page marker and unit resource numbers, so its broad exact operation is `ItemInfo_DrawSprites`, not a name restricted to detail drawing. Its ability progress producer `0210e034` starts from the retained 0x100-byte 4bpp pattern, clips a 62-step ratio in tile/nibble units, and transfers the result to one of eight fixed offsets in ItemInfo OBJ texture storage. Zero denominator clears; numerator at/above denominator restores the full pattern. All calls feed ability-state progress values; no particular ability category or stat is invented.

The decimal renderer uses the same ItemInfo retained sprite atlas, not a standalone arbitrary font. It renders up to the caller digit count, optional signs, leading zeroes and overflow pattern; values above 999 otherwise clamp to 999. It remains `ItemInfo_DrawNumber` despite using the shared sprite packer. The unit labels use unit property nine/twelve directly as message IDs; their exact game category is not needed for `UpdateUnitLabels` and `ClearUnitLabels` and is not guessed.

The general text helper optionally checks/updates a u16 cached message ID, destroys a prior text object, fetches Msg_GetString and constructs the positioned text object. Its clear partner destroys an object and writes 0xffff to the paired cache. This is sufficient for `MenuText_UpdateCachedMessage`/`ClearCachedMessage` without inferring the content category. This evidence does not reinterpret Game04's mixed readiness predicate inputs as uniform object handles.

## ABI and ROM verification

`game_extra_05_disasm.txt` is direct objdump of original `extract/usa/arm9/arm9.bin` over the exact 47 configured function extents. Image SHA256 is recorded in both validation files. All 408 configured call/literal relocations inside those extents decode to the configured destination in original ROM. Function/module names are obtained from the stable namespace; matching virtual addresses in overlays are never substituted for main targets.

At 0210de60 the nonzero item path tests r1 and branches over the clear case, then changes only r0 to the stack texture buffer before the call at 0210de7c. Thus r1 retains caller item ID for `ItemIcon_CopyTextureAndGetPaletteIndex(buffer,itemId)` even though this C translation declares one argument. At 02101f60 and 021026ac the owner file handle is loaded into r0, tested against zero, then remains r0 at calls 02101f70/021026c0 to `FileEntry_IsDone(handle)` despite void prototypes. Exact words and actual contracts are retained in the ROM validation JSON. Tasks and the SubResPos loader yield through callback+0xc with argument one. No types, parameter declarations or hidden ABI behavior are changed by the proposed names.

## Completion check

All selected names are supported by operation, resource format or hardware destination and independent callers/callees. Complete canonical history (including drops), tools/renames.txt and all accepted queued *_out.tsv/*verified.tsv decisions were excluded. Proposed names are valid unique identifiers and absent from current config, source and headers. Projected source and object paths have no portable case-folded collisions. No globals are proposed from partial owner/member views. Forty-seven keep, zero fix, zero drop in the discovery output; unresolved candidates are separate leads, not accepted rows. All original/current hashes and 408 ROM relocations pass the read-only validator. Full compilation and original-ROM SHA1 gate remain parent-owned application checks.

## Per-symbol decisions

| Original symbol | Proposed name | Independently observed behavior |
|---|---|---|
| func_021013f4 | MenuGraphics_ResetSubDisplay | Clears sub OAM, uploads it, clears sub BG/OBJ VRAM under explicit bank mappings, and resets all four sub BG scrolls. |
| func_02101d1c | MenuGraphics_QueueSubObjPalette | Queues the loaded palette to sub OBJ palette RAM through ROM dispatch kind 0x1e and destination zero once. |
| func_02101d4c | MenuGraphics_UploadSubObjPalette | Flushes the loaded palette and sends it to GXS_LoadOBJPltt once, optionally retaining the source. |
| func_02101da8 | MenuGraphics_QueueSubBgPalette | Queues the loaded palette to sub BG palette RAM through ROM dispatch kind 0x1f and destination zero once. |
| func_02101df8 | MenuGraphics_UploadSubBgPalette | Flushes the loaded palette and sends it to GXS_LoadBGPltt once, optionally retaining the source. |
| func_02101e54 | MenuGraphics_PollPaletteTransfer | Waits until the palette source/destination transfer leaves the queue, then releases the source unless retained. |
| func_02101ea8 | MenuGraphics_ReleaseSubObjPalette | Invalidates the upload marker, optionally clears sub OBJ palette RAM at 0x05000600, and frees retained bytes. |
| func_02101f00 | MenuGraphics_ReleaseSubBgPalette | Invalidates the upload marker, optionally clears sub BG palette RAM at 0x05000400, and frees retained bytes. |
| func_02101f58 | MenuGraphics_FinishCharacterLoad | Completes the packed resource read, copies four header words and the character payload, and seeds an unallocated character destination. |
| func_0210206c | MenuGraphics_QueueSubBgCharacters | Allocates bytes in the selected sub BG character heap and queues the character payload to that offset. |
| func_021020b0 | MenuGraphics_UploadSubBgCharacters | Allocates a sub BG character offset, flushes bytes, calls the selected GXS_LoadBGnChar, and frees the source. |
| func_0210219c | MenuGraphics_PollCharacterTransfer | Waits for the character source/destination transfer to leave the queue and frees its temporary bytes using the recorded allocator. |
| func_0210221c | MenuGraphics_ReleaseSubBgCharacters | Optionally clears the allocated character range, releases the selected BG character heap allocation, and frees remaining source bytes. |
| func_021023e4 | MenuGraphics_QueueSubBgTilemap | Marks the tilemap destination zero and queues the loaded tilemap using the selected sub BG screen transfer kind. |
| func_0210241c | MenuGraphics_UploadSubBgTilemap | Flushes the tilemap, invokes the selected GXS_LoadBGnScr, and releases source bytes unless retained. |
| func_02102514 | MenuGraphics_PollTilemapTransfer | Waits for the tilemap transfer to leave the queue, then releases source bytes unless retained. |
| func_021025a8 | MenuGraphics_ReleaseSubBgTilemap | Optionally clears the selected G2S BG screen range, invalidates its upload marker, and frees any remaining tilemap bytes. |
| func_021026a4 | MenuGraphics_FinishSpriteLoad | Completes the resource read, rebuilds per-sprite OAM records from packed entries, and copies the trailing OBJ texture payload. |
| func_0210285c | MenuGraphics_QueueSubObjTextures | Allocates heap-10 OBJ texture space and queues the loaded sprite texture payload with transfer kind 0x23. |
| func_0210289c | MenuGraphics_UploadSubObjTextures | Allocates heap-10 OBJ texture space, flushes bytes, calls GXS_LoadOBJ, and optionally frees the source. |
| func_02102900 | MenuGraphics_PollSpriteTextureTransfer | Waits for the sprite texture transfer to leave the queue, then frees the source unless retained. |
| func_02102954 | MenuGraphics_ReleaseSprites | Releases OBJ texture allocation, every allocated per-sprite descriptor array, the descriptor table, and remaining source bytes. |
| func_02102a88 | MenuGraphics_DrawSubSprites | Packs the resource sprite list into gSubOamBuffer with position, shape, size, palette, priority and mode, advancing the shared OAM cursor. |
| func_02102c24 | MenuGraphics_DrawSubSpriteRange | Packs an inclusive selected range of resource sprite records into the current sub OAM cursor and advances it. |
| func_02102d24 | MenuGraphics_QueueSubOam | Queues all 0x400 bytes of gSubOamBuffer using the sub OAM transfer kind 0x22. |
| func_02102d44 | MenuGraphics_UploadSubOam | Flushes all 0x400 bytes of gSubOamBuffer and sends them to GXS_LoadOAM. |
| func_02102d6c | MenuText_UpdateCachedMessage | Skips an unchanged cached message ID, otherwise destroys the old object, fetches Msg_GetString and creates its positioned text object. |
| func_02102e30 | MenuGraphics_LoadSubResourcePositions | Reads literal menu/nc_rom/%s/SubResPos.bin with task yielding and copies the selected length-prefixed position section. |
| func_0210dd8c | ItemInfo_AllocateItemIconTiles | Allocates seven 0x80-byte icon character slots, using sub BG1 for slot six and BG3 for the others. |
| func_0210ddd4 | ItemInfo_ReleaseItemIconTiles | Releases the seven icon character heap allocations from their corresponding BGs and marks their offsets invalid. |
| func_0210de1c | ItemInfo_ClearItemIcon | Queues the zero icon tile block into the selected allocated icon slot on the caller-selected sub BG. |
| func_0210de50 | ItemInfo_UpdateItemIcon | Copies the caller item icon and palette, uploads its four tiles, and writes two tilemap rows; item zero clears the slot. |
| func_0210e034 | ItemInfo_UploadAbilityProgressBar | Builds a proportionally clipped 62-step 4bpp ability progress bar and queues its 0x100 bytes into the selected sprite texture slot. |
| func_0210e378 | ItemInfo_InitDetailPanel | Clears the complete detail owner, seeds its offscreen position, and invalidates ten text handles and ten cached message IDs. |
| func_0210e3e0 | ItemInfo_ClearDetailContent | Destroys and invalidates ten detail text handles and cached message IDs, then clears seven item icon slots. |
| func_0210e474 | ItemInfo_ResetDetailPanel | Clears detail content, reinitializes the panel owner, and resets sub BG3 scroll. |
| func_0210e494 | ItemInfo_PrepareView | Configures sub-screen BG layout mode four, resets view readiness and redraw controls, initializes the detail panel, and resets the shared sub display. |
| func_0210e4cc | ItemInfo_LoadViewGraphics | Loads the view resource set while yielding through the task callback, uploads graphics, captures 21 stat tilemaps in unit view, and marks the view ready. |
| func_0210e940 | ItemInfo_ReleaseViewGraphics | Releases the view palette/character/tilemap/sprite resources and shared data, frees 21 optional stat tilemaps, and resets the sub display. |
| func_0210ea28 | MenuText_ClearCachedMessage | Destroys the caller text object and invalidates its paired cached u16 message ID. |
| func_0210ea44 | ItemInfo_DrawNumber | Writes decimal digit sprites from the retained ItemInfo sprite atlas, handling sign, leading zeroes, maximum value and overflow presentation. |
| func_0210ecf4 | ItemInfo_UpdateDetailTransition | Advances the detail panel scroll state, rebuild request and replacement transition, handling page keys while the ability list is shown. |
| func_0210eed0 | ItemInfo_RebuildDetailContent | Updates equipment/item/ability text and icons, or regenerates unit ability list and progress buffers for the six-entry page. |
| func_0210f920 | ItemInfo_UpdateUnitLabels | Refreshes the two positioned message labels when selected unit properties nine or twelve change. |
| func_0210f9ec | ItemInfo_ClearUnitLabels | Destroys both unit label text objects and resets their cached message values. |
| func_0210fa20 | ItemInfo_DrawSprites | Draws the detail frame, item/ability progress decorations, page marker and unit resource values into the shared sub OAM buffer. |
| func_021104a8 | ItemInfo_UploadStatTilemap | Flushes the selected 0x68-byte stat tilemap and uploads its thirteen eight-byte rows into the fixed sub BG2 rectangle. |

## Supported layout for later scoped identifiers

These are field roles within the exact local partial types, not whole-owner global proposals. Their declared widths, padding and aliases remain unchanged.

| Local resource view | Proven fields | Still unresolved |
|---|---|---|
| Palette resource (0x24-byte callers) | +0 file handle; +4 packed read buffer; +0x10 payload byte count; +0x14 palette bytes; +0x18 destination marker, -1 before upload | +8/+0xc header metadata; complete meanings of allocator/retention word and heap selector |
| Character resource (0x24-byte callers) | +0 file handle; +4 packed read buffer; +0x14 payload byte count; +0x18 character bytes; +0x1c allocated BG character offset | Header metadata; numeric allocation policies beyond the tested allocator branches |
| Tilemap resource (0x28-byte callers) | +0 file handle; +4 packed read buffer; +0x14 payload byte count; +0x18 tilemap bytes; +0x1c upload destination marker | Other header words; enum labels for flags and resource modes |
| Sprite resource (0x28-byte callers) | +0 file handle; +4 packed read buffer; +8 sprite-list count; +0xc list array; +0x14 texture byte count; +0x18 texture bytes; +0x1c allocated OBJ texture offset | +0x10 payload metadata and complete flag policy names |
| Sprite list entry | u8 +0 record count; pointer +4 runtime records, each 16 bytes; records have signed x/y at +0/+2 and shape/size inputs at +0xb/+0xc | Hardware-specific category bytes and packed serialized gaps beyond established OAM consumers |
| ItemInfo icon slots | Seven u32 character offsets; 0x80 bytes each; slots 0..5 BG3, slot6 BG1; -1 released marker | Complete enclosing storage bounds/aliases for a global proposal |
| Detail ability buffers | ItemInfo+0x24 is 0x100-byte allocation of 8-byte ability list entries; +0x10 and +0x18 each 0x80 bytes for 32 pointer/value entries | Unknown filters/category codes, individual list bits, all sentinel semantics returned by shared resolver |

The ability progress call uses a numerator byte from the resolved ability-state pointer and a denominator from the paired value buffer. Only the ratio and progress presentation are named here; learned/mastered status bits and category names remain leads. Actual unit labels cache two u16 message IDs, not interchangeable pointer/handle values. All locals remain research evidence for a later scoped, separately reviewed identifier patch.

## Independent evidence correction

The PrepareView reason now describes sub-screen BG layout mode four. Its actual callee `func_020a1b3c` calls `GXS_SetGraphicsMode(0)` and writes sub-display/BG control registers; case four configures those hardware layout values. It performs no heap operation. The previously stated heap interpretation is withdrawn. The supported `ItemInfo_PrepareView` name, all47 kind/old/new/verdict tuples, original C ABI and source bytes are unchanged. Original final artifacts are preserved under `game_extra_05_independent_original/`; the guarded correction manifest records old/new hashes.

## Independent main-helper review

# Independent review: Game05

PASS for all 47 proposed functions: 27 MenuGraphics, two MenuText and 18 ItemInfo. No globals are proposed and no semantic blocker remains. The root-confirmed current baseline is naming-tree checkpoint `15e92cf9`; its exact source bytes, rather than the initially older main checkout, are the review authority.

One reason-only correction was required and root applied its guarded research-artifact update: `ItemInfo_PrepareView` configures sub-screen BG layout case four through `func_020a1b3c`; that helper writes display/BG control registers and calls GXS_SetGraphicsMode. The prior heap interpretation was unsupported. The function name remains accurate. All 47 kind/old/new/verdict tuples are unchanged, and all five original artifacts are preserved under `game_extra_05_independent_original/`.

Corrected TSV SHA-256: `05e689f0220c9e734660e6be6ce83b65a34e38a64592d8b5c0c0d4e264b7e582`. Corrected evidence: `7e20535a56679c43f91fc71a6e174dd5870706862dd5c6a522f6e286b9155835`. Corrected validation: `1545ca72c9381a34e36129e3ec703ba95517b7410bed43d108b8bb465f3cbd25`. Every corrected hash and preserved original backup was independently rechecked after root application.

## Semantic review

All 47 actual registered C bodies were read (1,868 lines), with direct-caller contexts and decisive resource, hardware, transfer, file and ItemInfo consumers. `game_extra_05_independent_semantics.json` records a separate rationale for every row; the same 47 PASS decisions are embedded in the proofs.

The MenuGraphics namespace is supported by actual shared owners in shop overlay008, auction overlays004/005, overlay006 and other menu consumers. No exclusive ItemInfo ownership is inferred for these helpers. Palette/character/tilemap/sprite queue, direct upload, poll and release operations agree on their resource fields, allocation/retention branches and exact hardware destinations. Original unknown option bits, allocation policies and malformed/underdeclared prototype views remain unchanged.

The original ROM queue table has twelve independently checked relevant entries: kinds 0x14..17 call GXS_LoadBG0..3Char; 0x18..1b call GXS_LoadBG0..3Scr; 0x1e calls GXS_LoadOBJPltt; 0x1f calls GXS_LoadBGPltt; 0x22 calls GXS_LoadOAM; 0x23 calls GXS_LoadOBJ. The actual ITCM dispatcher forwards source,destination,length, and the submitter records those operands. Palette implementations independently identify sub-OBJ 05000600 and sub-BG 05000400. No queued/direct palette destination is assigned by adjacency.

Character and tilemap finishers copy their actual packed headers/payloads; sprite loading builds 16-byte runtime records from 20-byte packed records. Renderers consume those records and advance the shared sub-OAM cursor. Queue names describe scheduling, direct upload names describe the actual GXS calls, and polling means the exact source/destination pair is absent from the queue, with the original lifetime policy preserved.

MenuText helpers operate on caller objects and optional cached u16 message IDs, with independent shop and ItemInfo users. The position loader's original ROM literal is `menu/nc_rom/%s/SubResPos.bin`; its four section lengths and cumulative section selection establish the operation while yielding through task+0xc. No complete coordinate-owner interval is inferred.

The ItemInfo names cover actual view preparation/loading/release, seven icon allocations and BG routing, detail-panel content/state, unit-label caches, numeric/item/ability sprite drawing and the stat rectangle uploader. The full detail initializer remains 0x50 bytes with ten handles and ten cached u16 IDs. The view setup/release loops remain 21 pointers: current BG2 plus 20 loaded alternatives, each 0x68 bytes and thirteen rows of eight bytes. The progress producer clips its retained 4bpp pattern using the observed 62 scale and queues 0x100 OBJ bytes; its callers supply resolved ability progress values. Numeric flags, category meanings, individual stat identities and atlas entity labels are not invented.

`ItemInfo_DrawSprites` is appropriately broad: it handles panel/ability/page decorations and unit resource values. The number renderer uses the retained ItemInfo atlas and decimal digit/sign/overflow logic; it is not mislabeled as a generic font API.

## Original ARM ABI proof

The item updater's exact nonzero path is:

- 0210de58 saves slot r0,0210de5c saves BG r2, and 0210de60 compares r1 without changing it.
- 0210de64 branches to 0210de78 when item ID is nonzero, skipping the zero-path instruction that changes r1.
- 0210de78 puts the stack buffer in r0; 0210de7c is BL 020a51d4, the exact main ItemIcon_CopyTextureAndGetPaletteIndex target.
- The callee saves incoming r1 at 020a51d8, saves the buffer at 020a51dc and forwards that saved item ID into bank lookup at 020a51e0/020a51e4. It subsequently uses the item index for palette bits and the 0x80-byte texture copy.

Actual equipment-detail callers pass five equipped u16 item IDs in r1; ItemInfo_UpdateItemName passes its selected itemId. This proves ItemInfo_UpdateItemIcon despite the one-argument copier extern declaration and misleading existing parameter spelling. Those incomplete declarations remain unchanged.

Original character/sprite finish calls 02101f70/021026c0 target main 02020000 FileEntry_IsDone. Owner file handles are loaded into actual r0 before the zero tests and survive to these calls despite void prototypes. The actual callee LDRSB reads state from incoming r0 and compares state 3. Task callback argument/order and all other original C signatures are preserved; no ABI repair is part of this batch.

## Independent mechanical verification

The new independent audit does not run the author's generator/validator.

- All 514 stable snapshot files equal their recorded hashes and current naming-tree bytes. Each of 469 immutable discovery sources was independently reconstructed with exactly the approved ItemInfo scoped proposals (13 included owners), then the 89 authorized substitutions and filename moves. Every result equals current source; 41 dependencies changed and 428 did not. Discovery originals were not translated in place.
- All 47 are complete registered **main ARM C** owners with exact configured start/end, previous boundary, every contained symbol and next boundary recorded. The inventory includes all 9945 named/anonymous symbols across 21 namespaces. No stale C draft or overlay virtual-address conflation is used.
- All 408 contained relocations were freshly parsed from current config and decoded from original main ROM. Every branch/literal has the configured main-qualified target. 419 incoming references were also decoded:288 main, 23 ov004, 32 ov005, 28 ov006, 29 ov008, one ov009 and 18 ov010.
- The original main image SHA-256 is `35c0a8507eb0ec8fc8b0b91796fe5ace0f49fc6a743d8d355060ad0138434330`. Independent disassembly of all 47 envelopes and decisive ABI dependencies is saved separately.
- All direct source references were independently rescanned and match the module-qualified caller inventory. Entire canonical history (drops included), registry and 77 current accepted-queue/history inputs have no conflicting owner/name. Proposed identifiers are valid/unique and absent from current source/headers/config; portable source/sidecar/directory and object paths have no collision.
- The corrected audit passed under dynamically recorded pyenv Python 3.14.4 and Apple Python 3.9.6, with full executable/resolved paths and sys.version captured. Proof structures are identical except those runtime records.

## Preserved uncertainties and scope

All eleven unresolved leads remain deferred, including the atlas permutation, range-only unit/ability classifiers, unknown filter/mode bits and incomplete global resource/coordinate ownership. None is accepted in these 47 function rows. No source type, declaration, expression, control flow, layout or ABI changed during this review. The reviewer made no production/config/Git mutations and ran no build. Root owns identifier application, matching checks and the full-ROM checkpoint gate.

## Auction operations

# Overlay extra01: Auction support operations

**33 accepted functions,0 globals.** Frozen namespace baseline **15e92cf9**, source/config root `/Users/jocole/misc-repos/ffta2-decomp-naming`. TSV SHA256 `cefae447c2babd855763932768035552cd2188a767b15fc5f3380865052f0dc7`. No production/Git/config changes or builds. No previous canonical-drop resolution.

## Actual initial module inventory

Overlay001 has no configured symbols,registered sources or relocations. Its original32-byte image is entirely zero. Overlay002 has exactly one412-byte registered ARM function,already named Setup_SequenceStep;the original image is416bytes. Both load at0x02132fc0. Their NDS overlay-table constructor ranges each contain a four-byte zero word while configured .ctor ranges are empty. These facts do not establish additional functions or data owners;no zero bytes are renamed or declared padding-owned objects. Original binaries equal extracted originals,with hashes/ranges/metadata captured in overlay_extra_01_validation.json and frozen config.

Main scene task020da84c provides actual module2 provenance:state0 stores1 and loads Overlay_LoadSlot(2),default forwards the task to0x02132fc0,and state8 unloads before requesting scene9. Setup_SequenceStep then sequences resource/index initialization,file/load polling,event queue startup and common-bank switching. The incoming relocation lists multiple possible overlays,so the proved slot2 loading context—not the shared numeric address—selects Setup_SequenceStep. Root then explicitly broadened the investigation into remaining nonempty overlays.

## Selected partition and scope checks

All33 proposed owners belong to ov004,whose Auction identity is already established by Auction_Main,existing bidder APIs,named resource files and original runtime consumers. Root received the exact33-owner partition before deep work. There are no main,ov001 orov002 proposals.

Every selected C file is registered complete with the configured ARM address/size. Registry,full canonical history (including dropped decisions),all78 recursive accepted queue/verified tables (including Game05) and projected portable source/object paths are clear. No existing accepted pair is recycled and no historical drop is silently superseded. The complete input snapshots,source paths and query lists are in overlay_extra_01_validation.json.

## Cache allocation callbacks and hidden ABI

Auction_InitSpriteSystemTask installs the first three callbacks into SpriteResource primary/fallback/read slots. Actual cache decode,table-read and UpdateLoads implementations consume those slots. Primary forwards(6,absSize,4,0);working storage forwards(5,absSize,4,input<0?0:1);read forwards(5,absSize,4,0). The third operand4 is unused by the actual Mem_AllocFromHeap definition. Its fourth input selects a fixed signed alignment request:zero gives-0x20,nonzero gives+0x20,if allocation proceeds. Primary/read therefore request-0x20;work requests-0x20 for negative input,+0x20 otherwise. This is not a four-byte alignment contract. Incoming r2 is not read by original0201f134..0201f184;fourth input r3 is saved in r5,then selects r4=+32 or-32 before it is forwarded in r2 to NNS_FndAllocFromExpHeapEx. The current parameter names heapId,size,unusedParameter,fromFront and prior locals_heap_map.tsv explicitly identify the unused third input. No existing scoped name correction is needed. See overlay_extra_01_allocator_correction.json and overlay_extra_01_allocator_erratum_proposal.json for exact proofs and the additive historical erratum proposal. The existing cache calls its working-storage hook allocFallbackBuffer. SpriteResource_AllocBuffer first calls cache+0x3dd8 with the supplied size and returns that result if nonzero;only a zero result reaches cache+0x3ddc with the same original size. Thus a zero-primary-result fallback is proved,alongside the direct table/frame work allocations;the reason the primary returned zero is not classified. The broad final function name remains AllocateSpriteWorkBuffer. These names identify allocation-hook roles,not standalone reads or assumed content layouts. Original wrappers conditionally negate the signed input and tail-BX to Mem_AllocFromHeap,retaining its r0 result despite void C drafts. No signature,INT_MIN behavior or caller prototype is repaired.

SpriteResource_StartAnimationTableRead has an underdeclared callback:the C pointer says(void),but original0203c9c4 obtains file size in r0,0203c9d0 saves it without replacing r0,and0203c9d4 BLX forwards that same size to the working-storage allocator. Returned r0 is stored as the read buffer. This proves actual argument/result forwarding rather than trusting the draft prototype.

The other four callbacks are installed into the actual SpriteAnim manager texture/palette alloc/free slots. SpriteAnimLayer_Update calls texture hooks before upload channel0 and palette hooks before upload channel1;default manager initialization uses the corresponding named texture/palette APIs. Therefore texture/palette roles are not guessed from heap13/14 alone. These Auction allocators tail-forward size to Heap_AllocById(13/14). Free adapters push incoming r0-r3 and pass a pointer to their saved first argument to Heap_FreeById. That helper may write-1 to the saved copy,not to arbitrary caller storage. Original variadic signatures and callback types stay unchanged.

| Original pointer word | Proposed callback | Actual registration/consumer role |
|---|---|---|
| 0x021335d4 | Auction_AllocateSpritePrimaryBuffer | SpriteResource cache+0x3dd8; decode output and range-pool bookkeeping |
| 0x021335d8 | Auction_AllocateSpriteWorkBuffer | SpriteResource cache+0x3ddc; file/table/frame bookkeeping allocations |
| 0x021335d0 | Auction_AllocateSpriteReadBuffer | SpriteResource cache+0x3de0; resource read buffers |
| 0x021335e0 | Auction_AllocateSpriteTexture | Manager+0x5fb8,outer+0x9da4; texture storage before upload kind0 |
| 0x021335e4 | Auction_AllocateSpritePalette | Manager+0x5fbc,outer+0x9da8; palette storage before upload kind1 |
| 0x021335e8 | Auction_FreeSpriteTexture | Manager+0x5fc0,outer+0x9dac; actual texture release path |
| 0x021335ec | Auction_FreeSpritePalette | Manager+0x5fc4,outer+0x9db0; actual palette release path |

## Sprite command/cache behavior

The two cache entries are real context-owned0x14-byte nodes. FindOrRecycleSpriteCacheEntry searches unused entries without marking one;when full,it takes the actual list tail,removes that context attachment/list entry and releases its SpriteAnim before returning the node. The caller zeroes/reserves it. No guessed LRU enum,full-pool guard or unproved ownership is introduced.

ProcessSpriteAnimationCommand preserves direction changes,current-entry selection,frame reset,pause/loop bits,list ordering and context attachment registration. Its nonzero result comes from an opaque0x1000 flag query in the existing-state path. That flag is not called finished/loaded;the separately named queue processor consumes the command only when this result is nonzero. New/create paths return0. The original unreachable return and unchecked conditions remain intact.

The command pool has24 entries of0x18 with use word+8. FindFreeSpriteCommand does not reserve. QueueSpriteAnimationCommand clears/marks/stores kind0,animation ID,direction and the booleans whose downstream uses prove pause/loop effects,then appends. FlagA is passed in r3 and saved by MOV r5,r3 at02133904. Only flagB,the fifth input,is a stack argument:entry[sp],read as[sp,#24] at02133950 after the six-register push. SetSpriteUpdatesPaused controls only the saved update task;the separate draw task is not paused by this helper.

## Main and auxiliary graphics owners

The existing gAuction global is viewed differently by partial C drafts. The primary graphics pointer is its first word,the auxiliary pointer is+4,and main auction runtime is+8. Names here describe concrete allocated contexts and consumers,without claiming a new global layout or merging partial views.

BeginMainGraphicsLoad allocates/clears0xb4 and initializes four requests for packed menu IDs0x50/0x4f/0x53/0x53. FinishMainGraphicsLoads waits for resource/tilemap loads then clears the fourth request buffer through its original pointer/size. UploadMainGraphicsAndCreateText starts actual TransferQueue_Push-based graphics transfers,waits for GraphicsTransferQueue predicates,then creates stored text IDs. ReleaseMainGraphics destroys those text objects,releases four requests with original options,frees the owner and clears only its pointer. Load readiness and GPU-transfer completion remain distinct.

BeginAuxGraphicsLoad allocates/clears0x6c and starts IDs0x52/0x51 unless a proven-read but semantically opaque settings bit is set. FinishAuxGraphicsLoad waits for both loads,starts their actual graphics transfers and waits for completion. ReleaseAuxGraphics frees both requests/owner and clears+4. Numeric resource IDs,settings bit,request options and exceptional/null behavior remain unchanged. No guessed content/category label is assigned to these resources.

Original runtime resource identity:
- gMenuNcPakPathFmt at0x211e71c:`menu/nc_rom/%s/nc.pak`;logical string only,no new storage-extent proposal.
- gNaUnitAnimTablePath at0x211c0bc:`char/NaUnitAnimTable.bin`;logical string only,no new storage-extent proposal.

## Tilemap and bidder operations

The three tilemap helpers write32-cell-wide u16 maps. TwoDigitTileNumber uses signed value/10 and value%10 with two rows separated by+0x20 glyph offset and OR0x5000. DoubleHeightTileGlyph writes arbitrary base+value and base+0x20+value one row apart;it does not validate decimal digits. TwoColumnTileBlock repeats supplied top/bottom full tile words into a2-by2 footprint. Original signed/unsigned caller views,stack u16 inputs,unchecked ranges and truncating stores are preserved.

Existing Auction_IsBidderSlotActive and Auction_FindCurrentBidderIndex establish the bidder/slot models. Next/Previous scans include the supplied starting index and return4 on no active slot. FindLastActiveBidderSlot returns the highest active index or4;it is not a count. FindBidderIndex compares the input against signed-byte IDs in six0x118-byte records and returns6 on failure.

The two selection helpers are explicitly ascending/descending sequential scans. Each active slot may return early when Rand_NextU32(0)%50 is below the raw threshold;otherwise the most recently visited active slot becomes fallback. The result is not uniform random selection or a percentage-based API. Slot bounds,threshold comparison,random calls and fallback order remain exact,including unchecked input cases.

## Blink sprites and text creation

The auxiliary0x6c owner contains its two graphics requests through+0x4c,then four8-byte blink records through its end. FindFreeBlinkSprite searches active bytes without marking;StartBlinkSprite initializes one record with two signed metadata indices,zero counter/selector and an opaque OAM attribute. UpdateBlinkSprites clears the original sub-OAM range,draws active records through actual metadata/OAM composer,advances the counter and toggles between the two indices every24 calls,then flushes. Fixed128/96 anchor and draw attribute are preserved without assigning a gameplay indicator category. DeactivateBlinkSprite clears only the active byte.

The hidden StartBlinkSprite return is proved in original instructions:02134404 calls finder,subsequent instructions store through r0 without replacing it,and02134428 pops/returns. Caller02139eac saves r0 at02139f0c and02139f44,later forwarding each saved pointer into deactivation at02139f2c/02139f6c. Its void C draft and underdeclared caller types are retained. The update task adapter forwards an extra unused argument;no invented input parameter is added.

CreateTextObject initializes the actual text descriptor,scales coordinates by8,reads a message string except selector1 (saved metadata+0x18 through the existing special-string helper),and returns the created object ID. It does not classify that special saved string by assumed gameplay meaning. Original u16 message truncation and descriptor defaults remain intact.

## Per-owner proof and ABI

### Auction_AllocateSpritePrimaryBuffer

`func_ov004_02132fc0`: Installed as SpriteResource primary allocator; signed input is conditionally negated and forwarded to Mem_AllocFromHeap(6,absSize,4,0): third operand4 is unused by the allocator; fourth0 selects signed alignment-0x20 when allocation proceeds. Cache decode and manager range-pool creation consume the returned storage.

ABI: Input size r0; original tail BX preserves allocator result r0 although draft/extern declarations are void; signed negation/wrapping left as machine behavior.

### Auction_AllocateSpriteWorkBuffer

`func_ov004_02132fe0`: Installed as SpriteResource fallback allocator; absolute input size is passed as Mem_AllocFromHeap(5,absSize,4,input<0?0:1). Third operand4 is unused; fourth0 selects signed alignment-0x20 for negative input and fourth1 selects+0x20 otherwise,when allocation proceeds. Resource table/frame allocation consumers use this hook.

ABI: Input signed size r0; tail returns r0 pointer despite void draft. StartAnimationTableRead omits written callback input but ROM forwards file-size r0; allocator third input is unused; fourth input selects fixed signed alignment,zero=-0x20 and nonzero=+0x20. SpriteResource_AllocBuffer first calls cache+3dd8 with the supplied size;only when that result is zero does it call this cache+3ddc hook with the same original size. This hook also has direct table/work allocations. The reason for a zero primary result is not inferred.

### Auction_AllocateSpriteReadBuffer

`func_ov004_02133008`: Installed as SpriteResource read allocator; absolute input size is passed as Mem_AllocFromHeap(5,absSize,4,0). Third operand4 is unused; fourth0 selects signed alignment-0x20 when allocation proceeds. UpdateLoads uses this callback for actual resource buffers.

ABI: Signed size r0; original tail BX preserves returned r0; void C drafts and all types remain unchanged.

### Auction_AllocateSpriteTexture

`func_ov004_02133028`: Installed into manager texture-allocation hook; forwards input size to Heap_AllocById(13,size). SpriteAnimLayer_Update uses this hook for the texture buffer and texture upload path.

ABI: Size r0 becomes r1,heap13 r0; tail BX returns allocation r0 despite void C draft; no invented address units.

### Auction_AllocateSpritePalette

`func_ov004_0213303c`: Installed into manager palette-allocation hook; forwards input size to Heap_AllocById(14,size). SpriteAnimLayer_Update uses it for palette storage/upload.

ABI: Size r0 becomes r1,heap14 r0; original tail-return r0 retained despite void C draft.

### Auction_FreeSpriteTexture

`func_ov004_02133050`: Installed into manager free-texture hook; spills incoming r0-r3,passes saved first argument by address to Heap_FreeById(13,...). Actual layer texture release uses this hook.

ABI: Original variadic adapter,stack+8 after pushes points to saved r0. Heap_FreeById may overwrite that saved copy with-1; do not claim external caller storage is cleared.

### Auction_FreeSpritePalette

`func_ov004_02133070`: Installed into manager free-palette hook; spills incoming r0-r3 and passes saved first argument to Heap_FreeById(14,...). Actual palette release uses this hook.

ABI: Original variadic adapter and stack layout retained; address in incoming r0,Heap_FreeById return passes through,void caller convention unchanged.

### Auction_FindOrRecycleSpriteCacheEntry

`func_ov004_02133094`: Search two context cache entries for used==0;otherwise take list tail,unlink its context attachment,remove it from cache list and release its animation before returning reusable entry.

ABI: r0 sprite-system base,r1 context;r0 entry result. Finder does not mark entry; caller zeroes/reserves it. No null/full-list repair or guessed cache policy label.

### Auction_ProcessSpriteAnimationCommand

`func_ov004_0213314c`: Resolve or create the requested cached SpriteAnim,apply direction/frame/pause/loop fields,update current/list/attachment state;queue processor consumes this animation command only when returned nonzero.

ABI: r0 sprite system,r1 context,r2 command;r0 result uses opaque SpriteAnim flag0x1000 query. It is not called animation-finished or blanket resource-ready; unreachable source return retained.

### Auction_FindFreeSpriteCommand

`func_ov004_021338a4`: Search24 stride0x18 command-pool entries for zero use word+8;return first entry or null without marking it. Queue helper initializes and appends it.

ABI: r0 sprite-system base;r0 command pointer. No allocation or reservation inferred from search.

### Auction_QueueSpriteAnimationCommand

`func_ov004_021338ec`: Find command entry,zero0x18,mark used,type0,store animation ID/direction and two booleans mapped to pause/loop bits consumed by animation command handler,append context queue.

ABI: r0 context,r1 animation ID,r2 direction,r3 flagA; entry [sp] flagB (fifth argument). Exact u16 stores and flag coercions retained;full pool returns silently.

### Auction_SetSpriteUpdatesPaused

`func_ov004_021339a4`: Get saved sprite-system update-task handle;nonzero input calls Task_Pause,zero calls Task_Resume;missing handle no-op. Draw task is separate and untouched.

ABI: r0 pause flag;no claim entire Auction or drawing is paused.

### Auction_BeginMainGraphicsLoad

`func_ov004_021339e0`: Allocate/clear0xb4 primary graphics owner at first gAuction word,initialize four requests,queue packed menu resources0x50/0x4f/0x53/0x53 and text sentinel.

ABI: r0 heap argument;partial gAuction pointer view retained. Resource selector values and request flags stay numeric;no content category assumed.

### Auction_FinishMainGraphicsLoads

`func_ov004_02133b4c`: Wait through task+0xc until four primary resource/tilemap requests finish,then zero the owned request buffer using stored pointer and size.

ABI: r0 task;request completion is distinct from subsequent GPU transfer completion;post-wait buffer clear is included.

### Auction_UploadMainGraphicsAndCreateText

`func_ov004_02133c7c`: Start four primary graphics transfers,wait for their transfer predicates,then create stored text objects using participant-table values and the actual text creator.

ABI: r0 task;polls yield1. Text message mapping special0x20->0x32e8 retained;no guessed player/faction categories.

### Auction_ReleaseMainGraphics

`func_ov004_02133e24`: Destroy stored primary text objects,release four graphics requests with original options,free primary owner and clear first global pointer word.

ABI: No arguments;conditional text sentinel and original free order retained;no source type normalization.

### Auction_BeginAuxGraphicsLoad

`func_ov004_021341d8`: Unless opaque settings bit4 is set,allocate/clear0x6c auxiliary graphics owner at gAuction+4,initialize two requests and start packed menu resources0x52/0x51.

ABI: r0 heap argument;opaque settings flag interpretation unassigned. Four blink records occupy the following0x20 bytes through allocation end.

### Auction_ReleaseAuxGraphics

`func_ov004_021342a0`: If auxiliary owner exists,release both graphics requests,free0x6c owner and clear its global pointer.

ABI: No arguments;partial global view remains exact;no invented synchronous task join.

### Auction_FinishAuxGraphicsLoad

`func_ov004_021342f0`: Unless opaque settings flag set,wait for both auxiliary resource loads,start their graphics transfers,and wait for both transfer-completion predicates.

ABI: r0 task;yield callback+0xc receives1. Distinct load and transfer stages retained.

### Auction_WriteTwoDigitTileNumber

`func_ov004_02133eec`: Write val/10 and val%10 as adjacent glyph offsets and their second rows+0x20 in32-wide tilemap,with fixed palette bits0x5000.

ABI: r0 tilemap,r1 x,r2 y,r3 signed value,stack base u16. Signed divide/remainder,unchecked values and low16-bit stores retained.

### Auction_WriteDoubleHeightTileGlyph

`func_ov004_02133f60`: Write base+value and base+0x20+value to cells one tilemap row apart,OR0x5000,in32-wide map.

ABI: r0 tilemap,r1 x,r2 y,r3 value,stack base. It is not claimed to validate decimal digit range;original signed/u16 caller views unchanged.

### Auction_WriteTwoColumnTileBlock

`func_ov004_02133f94`: Write supplied top tile into two adjacent cells and bottom tile into corresponding cells one32-cell row below.

ABI: r0 tilemap,r1 x,r2 y,r3 top tile,stack bottom tile. Arbitrary full tile words preserved;not a texture upload.

### Auction_FindNextActiveBidderSlot

`func_ov004_021345e0`: Scan inclusive starting slot upward through3 using named Auction_IsBidderSlotActive;return first active slot or sentinel4.

ABI: r0 bidder index,r1 inclusive start;r0 slot. No wrap or out-of-range guard added.

### Auction_SelectActiveBidderSlotDescending

`func_ov004_0213461c`: Scan slots3 downward through supplied lower bound;for each active slot return early if Rand_NextU32(0)%50<threshold,otherwise retain most recently visited active fallback,or4 if none.

ABI: r0 bidder,r1 lower bound,r2 threshold;r0 slot. This is not uniform random selection,percent probability or always last-active;raw modulo50 and fallback order retained.

### Auction_SelectActiveBidderSlotAscending

`func_ov004_02134698`: Scan slots0 upward through supplied upper bound;each active slot may return on Rand_NextU32(0)%50<threshold,otherwise final visited active is fallback,or4 if none.

ABI: r0 bidder,r1 upper bound,r2 threshold;r0 slot. Nonuniform sequential selection and raw threshold units remain exact.

### Auction_FindPreviousActiveBidderSlot

`func_ov004_02134714`: Scan inclusive starting slot downward through0 using Auction_IsBidderSlotActive;return first active slot or4.

ABI: r0 bidder index,r1 inclusive start;r0 slot. No wrap or negative-index normalization invented.

### Auction_FindBidderIndex

`func_ov004_02134798`: Compare input ID against signed bidder-ID byte at six stride0x118 records+0x127;return matching index or6. Existing Auction_FindCurrentBidderIndex uses same records.

ABI: r0 bidder ID;r0 index;actual signed-byte extension and not-found6 retained.

### Auction_FindLastActiveBidderSlot

`func_ov004_021347d8`: Scan all four slots ascending and overwrite result for each active entry;return highest active index or4 if none.

ABI: r0 bidder index;r0 slot;distinct from count or next-slot query.

### Auction_FindFreeBlinkSprite

`func_ov004_021343a8`: Scan four8-byte blink records in auxiliary owner+0x4c for zero active byte;return entry or null,without marking.

ABI: No arguments;r0 entry pointer. Pool existence and capacity guards are not added.

### Auction_DeactivateBlinkSprite

`func_ov004_021343e8`: Clear supplied blink record active byte. Actual callers pass pointer returned by StartBlinkSprite and update loop tests this byte.

ABI: r0 blink record pointer;does not free graphics or allocation.

### Auction_StartBlinkSprite

`func_ov004_021343f4`: Get free blink record,mark active,store two metadata indices,clear counter/selector and store OAM draw attribute;update loop alternates the two indices every24 calls.

ABI: r0/r1 two signed16-bit metadata indices,r2 attribute. ROM retains returned entry pointer in r0 despite void draft;callers use result for DeactivateBlinkSprite. Null/full-pool behavior unchanged.

### Auction_UpdateBlinkSprites

`func_ov004_0213442c`: If auxiliary owner exists,clear sub-OAM range,draw each active record using one of two metadata indices,advance24-call toggle and flush OAM.

ABI: No arguments required by body;one task adapter forwards an extra unused argument. Fixed anchor128/96 and opaque draw attribute remain literal;not a gameplay indicator category.

### Auction_CreateTextObject

`func_ov004_02133bd8`: Zero text descriptor,convert supplied grid coordinates by8,obtain message string or special ID1 saved-metadata string,then create text object and return ID.

ABI: r0 message selector,r1/r2 coordinates;r0 object ID. Special1 path and original u16 message truncation/descriptor defaults retained;no guessed saved-name category.

## Frozen evidence and current compatibility

overlay_extra_01_disasm.txt contains all33 proposed original ov004 bodies. overlay_extra_01_supporting_disasm.txt contains actual module2 wrapper/entry,cache/manager consumers,graphics primitives and ABI caller evidence. The original main/ov001/ov002/ov004 reference images equal extracted originals. All111 proposed-function relocation words (93 ARM calls,18 literals),58 module-qualified incoming references and seven callback-pointer words are verified.

All378 source snapshots and15 config/registry/history/overlay-table snapshots are immutable. After parent applied efx_locals_02 on42 main owners,all42 current proposed hashes were verified and there were0 frozen source or owner overlaps:378 dependencies and15 config inputs remain exact. Compatibility is recorded in overlay_extra_01_post_efx_locals_02.json;no original snapshot was rewritten. Before final freeze,one proposed label was refined from FallbackBuffer to the broad WorkBuffer role. Its initial rationale incorrectly denied a proved fallback and is superseded:original SpriteResource_AllocBuffer ARM confirms the zero-primary-result fallback alongside direct work uses. The exact prior TSV/evidence/rationale and corrected proof are preserved in overlay_extra_01_pre_final_revision.json,overlay_extra_01_fallback_correction.json and their .snapshot archives. The later Menu01 composition is17 exactly reconstructed dependencies plus361 unchanged;all15 configs and33 overlay owners remain unchanged. See overlay_extra_01_post_menu_locals_01.json. The allocator interpretation correction changes only reasons/ABI evidence,not name/kind/verdict tuples. Historical reports and ledger rows remain immutable;the precise additive proposal is overlay_extra_01_allocator_erratum_proposal.json. This current naming root is used for preflight.

`python3 tools/rename.py check build/research/names/naming-pass1/overlay_extra_01_out.tsv` reports **33 valid,0 refused** before these names are applied. Actual source/config hashes and projected paths are rechecked. No production patch,config bound,new symbol alias,Git mutation or build was performed. Unknown setters/widget roles and the4-byte pointer inside an8-byte configured interval remain precise unresolved leads.

## Independent Auction review

# Independent review: overlay_extra_01

PASS for all 33 Auction functions, zero globals, against the frozen final package and current `15e92cf9 + efx_locals_02 + menu_locals_01` composition. No accepted name needs changing. Original source, types, expressions, control flow and underdeclared ABI remain intact. This reviewer made no production/Git/config changes and ran no build.

Final TSV SHA-256: `cefae447c2babd855763932768035552cd2188a767b15fc5f3380865052f0dc7`.
Final evidence: `a2829bf97f498e01b3e8bce3976101828e7790fd99b8af7d458861a1d2fa2e49`.
Final validation: `7caf0488523f72d702f7e7728771cb8089eb68ef351fc317b0c5e1895e025e5d`.
Final metadata: `3c61d9db69e6f085cc6cde789bee0b3dc5053ee9919720e96e309686409b4e41`.
Every final metadata artifact hash was independently verified. The 33 kind/old/new/verdict tuples are identical to the earlier TSV 5866e615...; only the first three allocator reasons were subsequently clarified. Earlier outputs are retained as historical snapshots.

## Evidence corrections resolved before acceptance

1. **Command argument locations:** flagA is incoming r3, saved in r5 at 02133904. Only flagB is the fifth argument at entry[sp], loaded at 02133950 from current[sp,#24] after the six-register push. The prior statement that both flags were stacked was corrected without changing names or code.
2. **Work allocator fallback:** actual SpriteResource_AllocBuffer first calls cache+3dd8 and returns immediately for a nonzero result; only zero reaches cache+3ddc with the original size. Original main 0203d064..0203d088 confirms the two BLX operations, zero comparison and conditional return. The earlier no-failover claim was withdrawn. Direct table/frame work allocations are also real, so Auction_AllocateSpriteWorkBuffer remains accurate. No reason for the primary zero result is inferred.
3. **Allocator alignment:** Mem_AllocFromHeap's third argument is unused; the wrappers' literal4 is not alignment. Original main 0201f138/13c saves size/fourth argument,0201f140 sets alignment+32,0201f174 selects-32 when the saved fourth argument is zero, and0201f17c forwards that signed value inr2 to NNS_FndAllocFromExpHeapEx at0201f180. Mem_GetHeapEntry consumes only heapId, and the actual NNS helper independently routes the signed alignment. The active reasons/evidence/models were corrected consistently. Existing unusedParameter/fromFront names are already supported by the prior scoped map.

The third correction also identifies a historical wording error in `docs/research/names/evidence-2026-11-24-sdk-overlay-efx.md:79` (original Script12 research report:20). The additive proposal is `overlay_extra_01_allocator_erratum_proposal.json`; its current document hash and exact paragraph were independently checked. Root owns that durable additive documentation update. Canonical accepted names and existing source parameter names need no change. The correction is limited to Mem_AllocFromHeap: NNS_FndAllocFromExpHeapEx really has a signed alignment parameter, while Mem_AllocSigned forwards its own signed-size/end choice through an ignored third literal. No historical research artifact was silently rewritten by this reviewer.

## Actual function semantics

All 33 registered C bodies (613 lines) and decisive caller contexts were read. `overlay_extra_01_independent_semantics.json` and the proofs contain a separate rationale for each row.

The seven allocation/free callbacks have exact registration and consumer identity. Cache+3dd8 supplies primary decode/storage and manager range-pool bookkeeping; +3ddc supplies work/table/frame allocations and the proved zero-primary-result fallback; +3de0 supplies resource read buffers. Manager texture/palette alloc/free hooks are established by actual layer texture/palette upload and release consumers and the default manager implementations, not by heap 13/14 proximity. Five allocators tail-BX to the correct main allocation API and preserve returned r0 despite void drafts. The two variadic free adapters spill r0-r3 and pass a pointer to the saved first argument; Heap_FreeById may invalidate that saved copy, not arbitrary caller storage.

The cache/command operations correctly describe unused-node search or tail recycling, animation-command processing, free command search, queue initialization and update-task pausing. Finders do not reserve entries. The command result uses an opaque 0x1000 query and is not mislabeled finished/loaded. Pause affects the update task, not the separate draw task. Numeric flags, unreachable source return and unchecked conditions remain intact.

The seven graphics operations distinguish primary and auxiliary owners, read completion from graphics-transfer completion, queued uploads, text creation and resource teardown. Partial gAuction views consistently place primary graphics at+0, auxiliary at+4 and main runtime at+8; no new global layout/extent is proposed. The three tilemap writers describe exact two-digit arithmetic, a two-row glyph and a two-column block without assigning an unproved widget/category meaning.

All six bidder operations agree with existing Auction bidder predicates and record consumers. Next/previous scans include their input index. The descending/ascending selection helpers perform per-active-slot modulo 50 threshold tests, otherwise keep the last visited active fallback; they are not uniform random or percentage APIs. Signed bidder ID bytes, six records, sentinel 6 and slot sentinel 4 are preserved.

The four blink operations use a four-entry, eight-byte record pool at auxiliary+4c, bounded by the actual 0x6c allocation. Active records alternate two metadata entries every 24 update calls, using an opaque draw attribute. The text helper uses an initialized descriptor, coordinates scaled by 8 and ordinary messages or special selector 1's saved-metadata+18 string; that string's gameplay category remains unknown.

## Fresh raw ARM ABI proof

**Blink result:** original ov004 021343f4 calls the finder at 02134404. Subsequent STRB/STRH operations initialize through r0 while leaving r0 unchanged through POP PC at 02134428. The actual caller invokes start at 02139f04/02139f3c, saves returned r0 into r6/r5 at 02139f0c/02139f44, then forwards those exact saved values to deactivation at 02139f2c/02139f6c. The void C definition and int-return caller declaration remain unchanged.

**Hidden work-buffer size:** main 0203c9c4 obtains FileEntry_GetSize in r0. The next ADD/LDR instructions affect r1; MOV r4,r0 saves the size without replacing r0. BLX r1 at0203c9d4 calls cache+3ddc with that same size, and returned r0 is stored as the read buffer. This independently proves the callback's argument/result despite its written(void) pointer type.

**Free adapters and tails:** exact original prologues show saved incomingr0 at currentsp+8 after both pushes. Five allocation wrappers load the correct main target into ip and BX ip without changing caller LR, preserving the allocator's result. No generic ABI assumption substitutes for these actual instructions.

## Exact scope composition and namespace

- All 378 immutable source snapshots retain their original hashes. Current dependencies independently reconstruct as 17 exact menu_locals_01 proposals plus 361 unchanged sources; every changed base equals its immutable discovery copy. No discovery snapshot was overwritten.
- All 34 current menu files and all 42 EFX files equal their exact proposed hashes. Menu/EFX scopes are disjoint; Auction 33 owners overlap neither scope. All 15 original config/registry/module inputs remain byte-identical.
- Every selected owner is a complete registered **ov004 ARM C** function with exact configured envelope, all contained symbols and neighboring boundaries. The full 9945-symbol inventory is module-qualified. Only the ov004 binary is used for these 33 bodies.
- All 111 contained call/literal relocations were freshly parsed and decoded. All 58 incoming references have explicit overlay(4) target qualification. Two main shared-base dispatch references name multiple possible overlays and were explicitly excluded from ov004 identity. Reused 02132fc0 alone does not establish a callback in another overlay.
- Seven callback installation words were checked against original ov004 bytes and actual registration/consumer fields. Original ov004 SHA-256 is `0ad1793fd56c4e3c10ff43d8cbc917ae03546e67e8c2a2b672d76c27238820d8`; original main SHA-256 is `35c0a8507eb0ec8fc8b0b91796fe5ace0f49fc6a743d8d355060ad0138434330`. Existing built images equal those originals; no build was invoked.
- Entire canonical history, current registry and 79 combined research/canonical inputs have no selected-name conflict. Source/header tokens and projected portable source/sidecar/directory/object paths are clear. No prior canonical-drop decision is superseded.
- Overlay001 remains a 32-byte zero image with no configured symbols. Overlay002 contains only already named Setup_SequenceStep; neither provides another accepted owner from its shared load address. Unknown selectors/setters and the partially bounded sprite-system pointer interval stay deferred.

All 33 required briefs were read and report registered matched sources. The primary graphics initializer's matching-guide/batch 602 nested-record/padding history was inspected and remains respected. Root logs contain 42 EFX MATCH and 34 Menu MATCH results; those code checks were observed, not rerun by this reviewer.

The independent audit runs under dynamically recorded pyenv Python 3.14.4 and Apple Python 3.9.6; exact executable/resolved paths and full sys.version are in the proofs. Proof structures are identical except runtime records. Original ov004 disassembly of all 33 functions and decisive ABI slices is saved separately. Root retains responsibility for global 80 application, final matching and original-ROM SHA-1 gating.

## Unresolved main-helper leads

```tsv
func_0210e294	Uploads a four-quadrant graphic from retained shared atlas using func_0210dd54 applied to item ability metadata.	Determine atlas entry entities from nc.pak resources 0x40 and the 0211e894 permutation before assigning a category/icon name.
func_0210dd54	Searches the zero-terminated byte permutation at 0211e894 for an input ID; both ItemInfo and 020a5450 use the result.	Trace the shared atlas and ability metadata field b1b/b1c/b1d; numeric permutation does not establish its domain.
func_0210f888	Partitions ability IDs into three ranges and returns codes one through three.	Prove the UI meaning of those three sprite categories from the corresponding resource frames; do not guess active/reaction/support labels.
func_0210f8ec	Maps selected unit property five values one through seven into sprite indices zero through six, else seven.	Identify unit property five from full data initialization and the atlas; numeric range alone does not establish race semantics.
data_021326e8	Seven icon character offsets are established by allocation/release and consumers.	Do not rename as a whole owner until next symbol bounds and all aliases establish the complete allocation.
data_02132ae0	The loaded sprite descriptor is used for ItemInfo digits, bars and frames.	Follow all aliases and bounding symbols before proposing a whole-owner global; no name in this pass.
data_02132c14	SubResPos section one supplies coordinate pairs and numeric sprite spacing.	Exact complete section size must come from the extracted file and all member views; trailing storage stays unclassified.
func_020efde8	Produces three twelve-byte item ability learning rows using ItemData_GetRecord.	Shared producer is support evidence only; confirm all field meanings with consumers before unit/ability helper naming.
func_020bbde8	Returns a unit ability byte pointer or sentinel after func_020bbb00 resolution.	Resolve search flags and sentinel semantics through 020bbb00 and all callers before a meaningful complete operation name.
func_0210eed0 local filter bits	Category selectors 0x60 through 0x64 and list filter bits drive ability grouping.	Preserve numeric modes and flags; establish independent table and filter semantics before future local/field naming.
func_0210fa20 sprite modes	Packed resource descriptors and numeric categories drive specialized status sprites.	Do not assign resource-value names or numeric enum labels until underlying unit properties and atlas are proven.
```

## Unresolved Auction leads

```tsv
func	func_ov004_0213398c		drop	Stores three u16 values at sprite-context+5c/+5e/+60; full transform/channel contract not independently established. No offset-based or guessed coordinate setter name.
func	func_ov004_0213399c		drop	Stores word+84; meaning of the wider draw/state field is not proved.
func	func_ov004_02133d98		drop	Creates selection-dependent text at stored text ID, but exact widget/content role requires additional actual selector/resource evidence. No title/header category inferred solely from screen position.
func	func_ov004_02133fb8		drop	Writes/restores a6-by2 tilemap region under Boolean input; full widget/mode contract remains unknown.
data	data_ov004_0213e0c0		drop	Four-byte sprite-system pointer is proved, but next configured named gAuction at0213e0c8 makes8-byte interval with4unclassified bytes; no whole interval ownership claim or new alias.
```

## Scoped bindings and preserved evidence

See `efx_locals_02_map.tsv` / `efx_locals_02_evidence.md` and `menu_locals_01_map.tsv` / `menu_locals_01_evidence.md`. Independent binding/reference/type/order/layout/macro/provenance checks pass for both exact patches. All 42 EFX and 34 menu owner checks print MATCH. All 122 pre-edit briefs are captured. Final selftests, exact production/durable review and the original-ROM gate are required before landing.

[Allocator contract erratum](allocator-contract-erratum-2026-11-24.md) records the corrected unused-operand contract without changing historical reports or ledger decisions.

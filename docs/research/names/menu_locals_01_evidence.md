# menu_locals_01 scoped naming

34 productive Game05 main ARM C owners; 217 declaration bindings and 1,012 identifier token edits. Zero noops. Only artifact files under build/ are written. Source root is `/Users/jocole/misc-repos/ffta2-decomp-naming` (resolved worktree path recorded in the manifest), checkpoint 15e92cf9 plus the disjoint, applied 42-owner EFX02 scope. Game05 function names are still anonymous and must be applied after this scoped patch. Exact base hashes are authoritative.

## Evidence and scope boundaries

The independent, corrected Game05 review is the semantic baseline. Its accepted TSV SHA256 is `05e689f0220c9e734660e6be6ce83b65a34e38a64592d8b5c0c0d4e264b7e582`; corrected evidence SHA256 `7e20535a56679c43f91fc71a6e174dd5870706862dd5c6a522f6e286b9155835`; corrected validation SHA256 `1545ca72c9381a34e36129e3ec703ba95517b7410bed43d108b8bb465f3cbd25`. Those exact artifacts and independent PASS decision were reread and hash checked. Current C bodies were independently reread along with decisive display, sprite, text, item-icon and shared overlay consumers. Every selected current base equals both the stable Game05 snapshot and the independent review's source hash.

The original assumption that all these helpers are ItemInfo-owned was rejected in Game05: actual shop, auction and other menu consumers share the graphics pipeline. Scope names describe resource fields and operations without imposing exclusive ItemInfo ownership. Original ROM table entries prove queued palettes, characters, tilemaps, OBJ textures and OAM destinations. The exact counter/record consumers prove list and sprite roles.

This pass deliberately leaves helper type names and all global identifiers unchanged. The partial struct types, conflicting pointer/u32 views, unused members, allocator policy words and bitfields retain their original declarations. No unknown enum values, atlas entities, unit/ability categories or resource flags are named. The three zero-argument shared graphics wrappers and the detail reset wrapper offer no useful scoped identifiers, so they are omitted. Detail teardown has only a reused loop counter and is also omitted. Thirty-four owners produce meaningful parameter, local or field changes.

All 19 prior maps were scanned, including EFX02 and the already applied ItemInfo scope. Owner normalization follows the actual registry transitively. There is no owner overlap. The new prefix was unused before initial capture; `menu_locals_01_initial_freeze.json` records all 34 exact source hashes before generation.

## Resource field decisions

Palette helpers use `palette`, `paletteByteCount`, `paletteData` and `paletteOffset` for the actual loaded source, transfer byte count and hardware destination/invalid marker. Original dispatch kind 0x1e calls sub OBJ palette upload; 0x1f calls sub BG palette upload. Release clear predicates become `clearPalette` and retain the exact 0x05000600/0x05000400 palette RAM writes. Policy word f20 remains opaque; its tested bit is not recast as a new flag field or enum.

Character helpers use `characters`, `characterByteCount`, `characterData`, `characterOffset` and `bgIndex`, established by actual SubBgChar allocation and GXS_LoadBGnChar consumers. The loaded data word is still u32 in the finisher's partial view and a pointer in other partial views. The finisher's first two fields are the actual file handle and raw read buffer. Other header words and allocator bits a/b remain unchanged. Release locals are the exact byte count and resolved character address. No source/destination order, arithmetic, free policy or early return changes.

Tilemap helpers use `tilemap`, `tilemapByteCount`, `tilemapData`, `screenOffset`, `bgIndex` and `screenAddress`, established by the original dispatch table and GXS_LoadBGnScr/G2S_GetBGnScrPtr consumers. The destination marker remains zero after upload and -1 before upload/release. A marker is not converted into an allocated screen owner. All unused metadata and retention/allocation flags keep their existing names and literal tests.

Sprite helpers use `spriteResource`, `fileHandle`, `readBuffer`, `listCount`, `lists`, `textureByteCount`, `textureData` and `textureOffset`. Each list has a u8 `spriteCount` and pointer `sprites`; runtime records are 16 bytes reconstructed from 20-byte serialized records. Loader locals identify the list index, sprite index, read offset, packed/runtime record pointers and the actual heap ID passed unchanged to Mem_AllocSigned. The controlling f20/f24 fields and unused +0x10 header word stay opaque. Release loops free exactly the existing nested arrays/table/texture. A texture source word is not retyped, and no retained data lifetime is changed.

## OAM packing decisions

Both renderers consume the same resource-list structure and write the shared sub OAM buffer. The runtime fields h0/h2 become `x`/`y`; bb/bc become `shape`/`size`, independently proved by `Oam_PackShapeAndSize` shifts 14 and 30. The palette byte becomes `paletteIndex` and the raw he value becomes `baseAttribute2`, rather than an unsupported tile-index-only interpretation. It is ORed unchanged into the output word alongside priority and palette. The output u32 and following u16 become `packedAttributes01` and `attribute2`. The shared control byte becomes `oamCursor` because it is read as the output cursor and incremented once per sprite.

Parameters identify `startOamIndex`, the source `spriteList`, `priority`, `paletteOverride`, and inclusive sprite-range endpoints. Locals identify source/output indices, OAM output pointer, source sprite, packed shape/size, palette index, base attribute2 and generic `spriteAttributes` returned by the existing hardware packer. Existing small coordinate names remain useful. Numeric mode inputs a6/a8 and source flag bytes b4/b6/b7/b8 stay opaque. All u8/s8 narrowing, inclusive end handling, negative fallback, signed coordinates and counter wrap behavior remain exact.

## Text, positions and ItemInfo decisions

The text updater receives the caller text-object ID address, a u16 message ID, x/y coordinates and optional cached u16 message ID. Its known local fields are x, y, `textData` returned by Msg_GetString and `messageId` copied into the text constructor. The object construction local becomes `textParams`. Third-output metadata at f14 is not guessed as length or width; other style/target arguments e/f and fields f10/f18 remain opaque. The clear helper destroys the caller object and writes 0xffff to the paired cached message ID, retaining its void-pointer declaration.

The SubResPos loader has an actual task callback, section index, destination, four section lengths, path, file handle, file size, file data, selected section data, header index and 0x10-byte header size. Its original ROM literal is `menu/nc_rom/%s/SubResPos.bin`; cumulative lengths select the section and exact section length is copied. Neither section-index enum meanings nor complete coordinate-buffer ownership are inferred. The task callback field is `yieldCallback`; its argument one and polling order remain unchanged.

Seven ItemInfo icon slots each own 0x80 bytes of sub BG character storage; slot six uses BG1 and the other slots BG3. Allocation/release index becomes `iconSlot`. Clear/update parameters identify icon slot, BG index and actual item ID. Locals identify the copied icon texture, palette index, reordered tile data, tilemap transfer kind, top/bottom row offsets and two tilemap row buffers. All literal coordinates, tile arithmetic, palette bias, allocation sizes and queue flags remain exact.

The detail initializer's complete 0x50-byte clear, ten text handles and ten cached u16 IDs are unchanged. Its proven partial fields become `scrollPosition` and `panelY`, matching transition/renderer use; the declarations remain u16 even though other views are signed. The text loop index becomes `textIndex`. No unproved detail-state fields are introduced.

View preparation renames only established shutdown/readiness/redraw fields. The independently corrected callee func_020a1b3c configures **display/BG layout case four**, not a heap: it calls GXS_SetGraphicsMode and writes display/BG control registers at 0x04001000/0x04001008+. This scoped patch does not rename the callee, its mode or any numeric selector and does not repeat the rejected heap claim.

The two unit label caches receive actual Msg IDs from unit properties nine/twelve. Their game categories remain unclassified. The unit pointer is `selectedUnit`; the first cache is `firstLabelMessageId`; the second retains the prior ItemInfo scope's `cachedTextValue` name for consistent partial views. It remains a u16 cached message value even though the existing readiness predicate passes it to an object-transfer check. Two coordinate pairs become first/second label x/y; the reused u16 local becomes `messageId`. No cache becomes a handle or pointer, and the incomplete declaration of the generic label updater remains unchanged.

The stat tilemap uploader receives `tilemapIndex` and uses `row` for its thirteen eight-byte rows. The unchanged established pointer view has 21 entries, not 20. No individual stat identities or array extent changes are introduced.

## Hidden ABI preservation

The existing item updater parameter `flag` is the actual item ID. Original ARM 0210de60 tests r1; 0210de64 jumps to the nonzero path, skipping the zero-path r1 write. At 0210de78 only r0 changes to the stack texture buffer, and the call at 0210de7c forwards the original r1 item ID into ItemIcon_CopyTextureAndGetPaletteIndex. The actual callee saves and consumes r1 for icon bank/palette/texture indexing. Thus `flag` becomes `itemId` at the exact original parameter binding, while the **one-argument extern declaration and one-argument call remain byte-for-byte unchanged except the selected buffer local spelling**. No prototype or call-argument repair is included.

Character/sprite finishers still declare FileEntry_IsDone(void) and call FileEntry_IsDone() with no C arguments. Actual ROM loads the file handle into r0 before the zero tests and preserves it through calls 02101f70/021026c0. Renaming the file-handle field does not add an argument or change register-shaping code. These underdeclared cases are asserted explicitly for both base/proposed files and preserved in the ROM proof JSON.

## Mechanical verification and application

`menu_locals_01_generate.py` uses Clang ARMv5TE AST declaration identities and exact DeclRefExpr/MemberExpr links, selecting each parameter/local/field within its owner and partial record. Complete before/after reference graphs agree by transformed declaration location. Declaration kinds, types and order agree. Every selected declaration has the intended post-name. Full lexical streams agree except the 1,012 exact selected identifier tokens, with whitespace, comments, literals, preprocessor lines, punctuation and numbers unchanged. Reverse edits reconstruct each immutable base byte-for-byte. Helper type names and external declarations are unchanged.

`menu_locals_01_verify.py` separately parses the unified patch, checks every original hunk line/count/position, reconstructs all 34 proposals and checks their manifest hashes. A read-only patch dry run passes all 34 paths without offsets, fuzz, rejects or failures. Source files are never patched by these scripts.

`menu_locals_01_extra_verify.py` checks actual Clang ARM record offsets, nested indentation, bitfield offsets, sizeof and alignment signatures before/after for all 34 owners. Raw layout dumps are retained separately. There are no local macro definitions/undefs and no selected macro-expansion edits; all preprocessor text remains exact. Global function/data and helper-type identifiers are unchanged. All 34 owners have exact complete registered main ARM C extents with no assembly file shadowing the selected C source; previous, contained and next symbols are retained in the audit.

The supplemental ROM check freshly decodes all 408 Game05 call/literal relocations from the original main image, with 157 inside this selected scope. It rechecks exact item-ID forwarding words, preserves independent callee consumption and file-handle ABI proof, and retains all twelve hardware dispatch entries. Original image SHA256 is `35c0a8507eb0ec8fc8b0b91796fe5ace0f49fc6a743d8d355060ad0138434330`. Independent semantic review artifacts and decisive current source models are hashed/frozen in the evidence package. Every initial/current/base source hash is rechecked after generation.

Apply `menu_locals_01.patch` only against the exact manifest bases, before the 47 Game05 global names. The complete generator, patch verifier and supplemental provenance/layout/ROM verifier pass under both pyenv Python 3.14.4 and Apple Python 3.9.6; exact executable paths and versions are retained in the runtime records. Parent owns independent review, application, matching checks and the full original-ROM SHA1 gate. No production source, config, tools or docs were edited; no Git command or build was run by this investigator.

## Completion check

All selected bindings are supported by actual data producers/consumers or hardware packing, with no unresolved assumption accepted as a name. Nineteen prior scopes are disjoint. The atlas permutation, range classifiers, unknown numeric modes/filter bits, unproved storage tails and resource policy bits remain the existing Game05 leads. No scope is expanded to repair unrelated types, prototypes, flags or behavior.

## Owner inventory

| Current owner | Pending Game05 name | Bindings | Identifier edits |
|---|---|---:|---:|
| func_02101d1c | MenuGraphics_QueueSubObjPalette | 4 | 12 |
| func_02101d4c | MenuGraphics_UploadSubObjPalette | 4 | 23 |
| func_02101da8 | MenuGraphics_QueueSubBgPalette | 4 | 12 |
| func_02101df8 | MenuGraphics_UploadSubBgPalette | 4 | 23 |
| func_02101e54 | MenuGraphics_PollPaletteTransfer | 4 | 15 |
| func_02101ea8 | MenuGraphics_ReleaseSubObjPalette | 4 | 15 |
| func_02101f00 | MenuGraphics_ReleaseSubBgPalette | 4 | 15 |
| func_02101f58 | MenuGraphics_FinishCharacterLoad | 6 | 51 |
| func_0210206c | MenuGraphics_QueueSubBgCharacters | 5 | 19 |
| func_021020b0 | MenuGraphics_UploadSubBgCharacters | 5 | 51 |
| func_0210219c | MenuGraphics_PollCharacterTransfer | 3 | 19 |
| func_0210221c | MenuGraphics_ReleaseSubBgCharacters | 8 | 37 |
| func_021023e4 | MenuGraphics_QueueSubBgTilemap | 5 | 14 |
| func_0210241c | MenuGraphics_UploadSubBgTilemap | 5 | 49 |
| func_02102514 | MenuGraphics_PollTilemapTransfer | 3 | 20 |
| func_021025a8 | MenuGraphics_ReleaseSubBgTilemap | 7 | 32 |
| func_021026a4 | MenuGraphics_FinishSpriteLoad | 17 | 108 |
| func_0210285c | MenuGraphics_QueueSubObjTextures | 4 | 16 |
| func_0210289c | MenuGraphics_UploadSubObjTextures | 4 | 25 |
| func_02102900 | MenuGraphics_PollSpriteTextureTransfer | 3 | 14 |
| func_02102954 | MenuGraphics_ReleaseSprites | 11 | 49 |
| func_02102a88 | MenuGraphics_DrawSubSprites | 22 | 86 |
| func_02102c24 | MenuGraphics_DrawSubSpriteRange | 25 | 73 |
| func_02102d6c | MenuText_UpdateCachedMessage | 10 | 38 |
| func_0210ea28 | MenuText_ClearCachedMessage | 2 | 4 |
| func_02102e30 | MenuGraphics_LoadSubResourcePositions | 12 | 56 |
| func_0210dd8c | ItemInfo_AllocateItemIconTiles | 1 | 6 |
| func_0210ddd4 | ItemInfo_ReleaseItemIconTiles | 1 | 7 |
| func_0210de1c | ItemInfo_ClearItemIcon | 2 | 4 |
| func_0210de50 | ItemInfo_UpdateItemIcon | 11 | 67 |
| func_0210e378 | ItemInfo_InitDetailPanel | 3 | 10 |
| func_0210e494 | ItemInfo_PrepareView | 4 | 8 |
| func_0210f920 | ItemInfo_UpdateUnitLabels | 8 | 25 |
| func_021104a8 | ItemInfo_UploadStatTilemap | 2 | 9 |

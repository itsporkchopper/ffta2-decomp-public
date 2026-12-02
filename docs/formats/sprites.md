# Sprites: unit sprite sets, menu unit images, unit faces

How the game stores and draws the battle/field unit sprites
(`char/rom/pak/UnitSst.pak`, `UnitCg.pak`, `char/NaUnitAnimTable.bin`),
the small menu unit images (`menu/atl_rom/atl.pak`) and the unit faces
(`menu/face_rom/face.pak`), from the matched loaders and the code that
consumes the loaded bytes.

Tool: `tools/ffta2sprite.py` (`check`, `list`, `info R`, `png`). PNG
previews go to `build/sprites/` (and `build/assets/sprites/` from
`tools/extract_assets.py`), never to git. Statistics come from
`python3 tools/ffta2sprite.py check` on the USA ROM.

## Unit sprite sets

### Loading

| step | evidence |
|---|---|
| Boot: `UnitCg.rom_idx` and `UnitSst.rom_idx` are read whole and kept | SpriteResource_LoadArchiveIndexes.c:15-26, SpriteResource_InitCache.c:10-11 |
| Cache init: `char/NaUnitAnimTable.bin` (`gNaUnitAnimTablePath`) is read whole and decoded | SpriteResource_StartAnimationTableRead.c:9-12, SpriteResource_FinishAnimationTableRead.c:15, SpriteResource_DecodeAnimationTable.c:6-7 |
| A request for (resource R, animation A) reads UnitSst entry R whole | SpriteResource_UpdateLoads.c:83-86 (entry = `request->resourceKey`, SpriteResource_RequestAnimation.c:45) |
| For each layer 0-3 and bank 0-1 whose anim-table bit is set, the entry with key `A << 8 \| bank << 4 \| layer` is decoded; the first time per resource also keys 0xf0 (palettes) and 0xff (frame table) | SpriteResource_UpdateLoads.c:139-176 |
| Each frame a command shows is read from UnitCg entry R as a byte range and decoded | SpriteResource_UpdateLoads.c:216-234 |

Both paks have 324 entries, all type 0 (archive.md); resource R is entry
R of both.

### NaUnitAnimTable.bin

| offset | size | field | evidence |
|---|---|---|---|
| 0 | 2 | decoded size | SpriteResource_DecodeAnimationTable.c:6 |
| 2 | 2 | not read; 0 | |
| 4 | .. | LZ8 stream (compression.md) | SpriteResource_DecodeAnimationTable.c:7 |

Decoded table:

| offset | size | field | evidence |
|---|---|---|---|
| 0 | 2 | not read; 324 (the resource count) | |
| 2 | 2 | stride - 1 (119) | SpriteResource_GetAnimationTableStride.c:4 |
| 4 + R*stride | 1 | row byte 0: not read; 16, 24 or 48 | |
| 4 + R*stride + 1 + A | 1 | layer mask of animation A: bit `layer + 4*bank` | SpriteResource_HasAnimationLayer.c:6-10 |

`SpriteAnim_Create` calls the stride function and drops the result
(SpriteAnim_Create.c:25), then fills the 2 x 4 layer slots from the mask
(:26-42). In the ROM: 5004 bytes decode to 38884 = 4 + 324 x 120; row
byte 0 is 16 in 84 rows, 24 in 163 and 48 in 77 (meaning unproven).

### UnitSst entry

A small binary search tree followed by LZ8-compressed blobs.

| part | layout | evidence |
|---|---|---|
| node i at 8*i | u16 key, u16 entry index, u16 greater child, u16 lesser child; 0xffff = none | PackedResource_FindNode.c:24-52 |
| walk | from node 0: equal returns, node key < wanted goes to the greater child, else the lesser | PackedResource_FindNode.c:35-48 |
| entry | at entry index * 16 from the file start | PackedResource_GetEntry.c:29 (`add r0, r0, r1, lsl #4`) |
| entry +0 | u16 decoded size, the buffer size and the returned byte count | SpriteResource_DecodeArchiveEntry.c:14, :16 |
| entry +2 | u16, not read | |
| entry +4 | LZ8 stream | SpriteResource_DecodeArchiveEntry.c:15 |

Keys (SpriteResource_UpdateLoads.c:144, :157, :168): `A << 8 | bank << 4 |
layer` an animation layer, 0xf0 the palettes, 0xff the frame table.
`SpriteAnim_Update` looks entries up with the same key, except that layers
above 0 use layer 1 when animation flag 0x20000000 is set
(SpriteAnim_Update.c:39-43).

Data statistics (no reader; `check`): the reachable nodes are exactly
0..N-1 in every file and the tree is in search order. The 8 bytes after
the last node are `u16 0, u16 file size / 16, u32 0` in all 324 files,
then zeros to a 16-byte boundary. The entry +2 word is 3 for all 17642
animation entries, 2 for every 0xf0 and 1 for every 0xff entry. Entries
follow in 16-byte steps with zero padding. Byte accounting over the 324
files: nodes 146320, trailer 2592, entry headers 73160, LZ8 1297659,
padding 143517, unaccounted 0. Every animation key the tree holds has its
bit set in the anim table and every set bit has its key (all 324 x 119 x
8 bits).

### Animation layer (decoded animation entry)

| offset | size | field | evidence |
|---|---|---|---|
| 0 | s16 | command count | SpriteResource_UpdateLoads.c:201, SpriteAnimLayer_Update.c:90, :98, :104 |
| 2 | 1 | alpha reduction: drawn alpha = (31 - this) * alpha / 31 | SpriteAnimLayer_Draw.c:56 |
| 3 | 1 | texture format code (below) | SpriteAnimLayer_Draw.c:111-123, SpriteAnimLayer_Update.c:109, SpriteAnim_GetPaletteData.c:21 |
| 4 + 16*i | 16 | command i | SpriteAnimLayer_Update.c:73, :76, :93 |

Command:

| offset | size | field | evidence |
|---|---|---|---|
| 0 | 1 | opcode | SpriteAnimLayer_Update.c:110, :168; SpriteAnimLayer_Draw.c:53; SpriteAnim_CollectLayerEvents.c:27 |
| 1 | 1 | palette index (units of 16 bytes), opcodes 1 and 5 | SpriteAnimLayer_Update.c:129, :169, :203; SpriteAnim_GetPaletteData.c:22 |
| 2 | 2 | duration in updates; 0 runs the next command in the same update | SpriteAnimLayer_Update.c:95-96, :224-225; SpriteAnim_CollectLayerEvents.c:38 |
| 4 | s16 | depth (z) offset of the quads | SpriteAnimLayer_Draw.c:139, :195 |
| 6 | 1 | draw flags: bit 0 drawn (ANDed with the caller's bit 0), bits 1-2 flip X/Y (XORed with the caller's) | SpriteAnimLayer_Draw.c:54-55, :151, :165 |
| 7 | 1 | frame (graphics id), opcode 1 | SpriteAnimLayer_Update.c:111-128; SpriteResource_UpdateLoads.c:184; SpriteAnim_CompactResourceBuffers.c:84 |
| 8 | s16 | event value, opcode 8 | SpriteAnim_CollectLayerEvents.c:30 |
| 10 | s16 | X offset | SpriteAnimLayer_Draw.c:79 |
| 12 | s16 | Y offset | SpriteAnimLayer_Draw.c:80 |
| 14 | 2 | not read; 0 in all 149617 commands | |

Opcodes with a reader:

| op | effect | evidence |
|---|---|---|
| 1 | load frame +7 (request its texels if not cached, upload them), set palette +1 | SpriteAnimLayer_Update.c:110-169; SpriteResource_UpdateLoads.c:183-196 counts the frames a layer needs |
| 5 | set palette +1 | SpriteAnimLayer_Update.c:168-169 |
| 6 | the layer is not drawn while this command runs | SpriteAnimLayer_Draw.c:53 |
| 8 | event: `SpriteAnim_CollectLayerEvents` returns the +8 values of the run of op-8 commands after the current one | SpriteAnim_CollectLayerEvents.c:20-39 |
| other | no reader found: the frame and palette stay as loaded, and Draw still applies +4, +6, +10, +12 | SpriteAnimLayer_Draw.c:49-54, :79-80, :139 |

ROM counts (`check`): op 0 268, op 1 96405, op 2 26850, op 3 832,
op 6 2547, op 8 22715; op 5 does not occur. What ops 0, 2 and 3 mean
beyond "keep the current frame" is unproven: no code compares the opcode
with them (grep of src/ for readers of `currentCommand`/`commandData`
and the SpriteAnim*/SpriteResource* families). All op-8 commands with
duration 0 are the 22665 events chained into the next command.

Texture format code (byte 3) and palette size:

| code | GX texture format (`format << 26`, src/ov000/GraphicsCommandPrimitiveQueueRuntime.c:737) | colour 0 transparent | palette bytes (SpriteAnim_GetPaletteSize.c:5-14) | ROM animations |
|---|---|---|---|---|
| 0 | 1 (A3I5) | no | 0x40 | 17409 |
| 1 | 6 (A5I3) | no | 0x10 | 0 |
| 2 | 4 (256 colours) | yes | 0x100 | 233 |

Every texel is one byte in all three formats. The split of a texel into
colour index and alpha (A3I5: index bits 0-4, alpha bits 5-7; A5I3: index
bits 0-2, alpha bits 3-7) is DS hardware behaviour (GBATEK), not something
the matched C proves. The 0x100-byte window for code 2 holds 128 colours;
no texel in the 58 frames of the 10 code-2 resources is above 127
(data statistic). No resource mixes codes.

### Palettes (key 0xf0)

Raw BGR555 colours. The palette a layer uploads starts at
`index * 16 + bytes * paletteIndexOffset` and is `GetPaletteSize(code)`
bytes long (SpriteAnimLayer_Update.c:184-203, SpriteAnim_GetPaletteData.c:20-22;
the offset is a runtime layer field). ROM sizes: 64 to 768 bytes, most
128 or 192. Every op-1 command's window fits its palette blob (`check`).

### Frame table (key 0xff)

| offset | size | field | evidence |
|---|---|---|---|
| 8*g | 2 | offset of frame g's piece table in this blob | SpriteAnimLayer_Update.c:163; SpriteAnim_CompactResourceBuffers.c:85 |
| 8*g + 2 | 2 | texel byte count: read size, decode buffer size and upload size | SpriteResource_UpdateLoads.c:222-233; SpriteAnimLayer_Update.c:130-151 |
| 8*g + 4 | 4 | byte offset of the LZ8 stream in UnitCg entry R | SpriteResource_UpdateLoads.c:224 |
| piece table +0 | s32 | piece count | SpriteAnimLayer_Draw.c:136 |
| piece table +4 + 8*j | 8 | s16 x, y, width, height | SpriteAnimLayer_Draw.c:145-218 |

No code reads a frame count; the tool takes the first piece-table offset
/ 8, which is a data inference. In the ROM the records and the piece
tables tile every decoded blob exactly (records 55576 bytes, piece tables
135956). Each piece is drawn as its own textured quad of width x height
texels starting `textureByteOffset` into the frame's texels; the offset
advances by width * height per piece (SpriteAnimLayer_Draw.c:146-150,
:226), so a frame's texels are its pieces one after another, each
row-major. Width and height go through `Texture_GetWidthCodeThunk` and
`Texture_GetHeightCodeThunk` (:155-156). Piece sizes in the ROM: 8x8 to
64x32 and 16x128/32x128; the texel byte count equals the sum of width *
height in all 6947 frames.

### UnitCg entry

One LZ8 stream per frame at the frame-table offset
(SpriteResource_UpdateLoads.c:224, :234), each decoding to exactly the
texel byte count. Between streams there are 0-3 zero bytes (4-byte
alignment) and nothing else: LZ8 3333570 bytes, padding 10254,
unaccounted 0 (`check`). The game reads `byte count` bytes, not the
stream length: 983 reads run past the end of their UnitCg entry and 4
past the end of the pak; the furthest ends 2400 bytes past the pak, still
inside pc.bin, and LZ8 stops at its own size (measured with the tool's
library, not printed by `check`). 107 of 6947 frames are named by no op-1 command.

## Menu unit images (atl.pak)

`MenuGraphics_BeginUnitResourceRead` opens entry N of
`menu/atl_rom/atl.pak` (N = `Unit_GetDataProperty(unit, 0xb3 or 0xb4) - 1` or a
special-case constant, MenuGraphics_BeginUnitResourceRead.c:23-57) and reads it whole
(:59-63).

| offset | size | field | evidence |
|---|---|---|---|
| 0 | 0x20 | 16-colour BGR555 palette | MenuGraphics_PollUnitResourceRead.c:10 |
| 0x20 | 1 | image count; copied out only when the caller passes a pointer as the third argument, and all six callers pass 0 | MenuGraphics_PollUnitResourceRead.c:11; MenuGraphics_PollUnitResourcePreload.c:46, MenuGraphics_UpdateUnitAnimationAndPalettes.c:46, MenuGraphicsUnitStripDisplayRuntime.c:946, MenuGraphics_PollMirroredUnitPreviewLoads.c:35, MenuGraphics_FinishMirroredUnitBg2Images.c:31, MenuGraphics_PollUnitResourceSlotCleanup.c:30 |
| 0x21 + 0x280*i | 0x280 | image i: 20 4bpp 8x8 tiles | MenuGraphics_CopyUnitImageFromReadBuffer.c:7-8 |

The 20 tiles form a 4 x 5 tile (32 x 40 pixel) image, row-major: the BG2
map entries are consecutive tile numbers, 4 per row, 5 rows
(MenuGraphics_BeginUnitBg2ImageLoad.c:29-48). Mirrored previews flip each
tile with `Graphics_Flip4bppTileHorizontally`
(MenuGraphics_PollMirroredUnitPreviewLoads.c:40). Callers read images 0
(MenuGraphics_PollUnitResourcePreload.c:50), 1 and 2 (the
`alternateImageFrames`, MenuGraphics_UpdateUnitAnimationAndPalettes.c:47-48,
cycled with image 0 by an animation step every 12 updates, :57-77) and 3
(MenuGraphicsUnitStripDisplayRuntime.c:951,
MenuGraphics_FinishMirroredUnitBg2Images.c:32). The other four callers of
`MenuGraphics_BeginUnitResourceRead` (MenuGraphicsUnitStripModeRuntime.c:147, :164, :192; MenuGraphicsUnitStripModeRuntime.c:317;
MenuGraphics_RefreshUnitResourceAndStatusIcons.c:19;
MenuGraphics_ReloadCachedUnitResources.c:19) store the buffer in the entry
pointer at +0x2ec that MenuGraphicsUnitStripDisplayRuntime.c:946-953 passes
to the same two helpers. No reader of image 4 was found.
ROM: 261 files, count byte 5 in all, then 3 zero bytes (0x21 + 5 * 0x280
+ 3 = the exact size).

## Unit faces (face.pak, UI texture)

`UiTexture_RequestFaceById(id)` loads entry `id` of
`menu/face_rom/face.pak` (UiTexture_RequestFaceById.c:16-18, via
UiResourceLoadRequestRuntime.c:116-121) into a UI texture cache entry
flagged 0x20 (:22). The loaded file is a UI texture, the same layout that
`menu/dst_bin/%s_dst.bin` textures use (UiTexture_GetOrLoad.c:25-34): both
requests have type 1 and go to the same parser
(UiResourceLoadRequestRuntime.c:137-139), `UiTexture_PrepareDataAndQueueUploads`
(src/main/UiTextureCacheStorage.c:294-373):

| offset | size | field | evidence |
|---|---|---|---|
| 0 | 2 | palette byte count | include/ui_texture_cache.h:7; UiTextureCacheStorage.c:341, :370 |
| 2 | 2 | width | ui_texture_cache.h:8; UiTextureCacheStorage.c:211-228, :264-271 |
| 4 | 2 | height | ui_texture_cache.h:9; UiTextureCacheStorage.c:229-263, :270 |
| 6 | 1 | format: 0 -> GX 2 (4 colours), 1 -> 3 (16), 2 -> 4 (256), 4 -> 1 (A3I5), 5 -> 6 (A5I3) | ui_texture_cache.h:10; UiTextureCacheStorage.c:200-209, :342 |
| 7 | 1 | rectangle count; doubled when the cache entry has flag 0x20 (faces) | ui_texture_cache.h:11; UiTextureCacheStorage.c:343-345 |
| 8 | 8*n | rectangles: u16 x, y, width, height | ui_texture_cache.h:14-19; UiTextureCacheStorage.c:351-358 |
| 8 + 8*n | .. | texels: width*height bytes, /4 for GX format 2, /2 for format 3 | UiTextureCacheStorage.c:361, :264-275 |
| after the texels | palette byte count | palette | UiTextureCacheStorage.c:362, :370-372 |

For a face the first n/2 rectangles are source rectangles in the texture
and the second n/2 their destinations: x is added to (or, mirrored,
subtracted from) the draw position, y is subtracted from it
(UiTexture_DrawPairedRectList.c:30-53, UiTexture_GetRect.c:12-17).
ROM: 283 faces (entry 0 is a type-7 missing entry), all format 2 (256
colours) with a 0x200-byte palette; header, doubled rectangles, texels and
palette add up to the exact size of every file; each source rectangle
has the same width and height as its destination. The bit order of
2/4bpp texels (lowest bits leftmost) is DS hardware behaviour (GBATEK);
faces do not use it.

### UI textures by name (menu/dst_bin)

`UiTexture_GetOrLoad(name)` prints `menu/dst_bin/%s/%s_dst.bin` (with
Language_GetResourceCode) for the 20 names in
`gUiTextureLocalizedResourceNames` and `menu/dst_bin/%s_dst.bin` for any
other name (UiTexture_GetOrLoad.c:25-30, UiTexture_UsesLocalizedPath.c:12-17,
`gUiTextureLoadLocalizedPathFmt`, `gUiTextureLoadSharedPathFmt`), and the
file goes through the parser above without the face flag
(UiTexture_GetOrLoad.c:34, :41). `check` resolves the 20 localized names
in all four languages: all 80 paths resolve to files that parse as UI
textures with full byte coverage, 80 distinct files. The code also
passes 35 literal names (`g*TextureName` symbols in ARM9 and the
overlays, e.g. ov009/SaveMenuRuntime.c:409-413,
ov015/StaffRollWindowRuntime.c:22-23); the 16 of them that are not
localized resolve through the shared path to UI textures too, so 96
files are named by code strings. 178 pc.bin files in all have the
layout (header, rectangles, texels and palette adding up to the file
size less 0-3 bytes). Other names come from loaded data
(`UiResource_QueueTexturePreloads` takes them from a resource,
UiResource_QueueTexturePreloads.c:24-33) or a format
(`gStaffRollTextureNameFormat`, ov015/StaffRollWindowRuntime.c:203, with
a page count from a timing table not computed here); those sources were
not traced, so 82 stay unnamed. As with every pc.idx name, a resolving
path is a candidate (archive.md): a made-up name usually resolves too,
and `sroll_%03d` resolves to a file with this layout for every number
tried, so these names rest on the code passing them, not on the hash.
`ffta2sprite.py png dst` writes the 80 localized ones.

## Menu graphics resources (nc.pak)

`MenuGraphics_BeginResourceLoad(state, entry, heap)` reads entry `entry`
of `menu/nc_rom/%s/nc.pak` (%s = us/de/es/fr, `gMenuNcPakPathFmt`) whole
(MenuGraphics_BeginResourceLoad.c:17-26). The entry has no type field:
the caller later finishes the load with one of four functions, which
fixes the layout:

| reader | layout | evidence |
|---|---|---|
| `MenuGraphics_FinishResourceLoad` (palettes) | u32, u32, u32 byte count, data | MenuGraphics_FinishResourceLoad.c:20-24 |
| `MenuGraphics_FinishCharacterLoad` | u32, u32, u32, u32 byte count, data | MenuGraphics_FinishCharacterLoad.c:17-28 |
| `MenuGraphics_FinishTilemapLoad` | the same 16-byte header, data | MenuGraphics_FinishTilemapLoad.c:22-33 |
| `MenuGraphics_FinishSpriteLoad` | u32 list count; per list u8 sprite count (+3 bytes copied, no reader) and 20-byte sprites; then u32, u32 texel byte count, texels | MenuGraphics_FinishSpriteLoad.c:29-60 |

The leading u32 words are copied into the load state (+8, +0xc, +0x10);
the upload functions use only the byte count and data
(MenuGraphics_UploadSubBgPalette.c, MenuGraphics_UploadSubBgCharacters.c,
MenuGraphics_UploadSubBgTilemap.c, MenuGraphics_UploadSubObjPalette.c,
MenuGraphics_UploadSubObjTextures.c); other readers of those words were
not searched. The menu and EFX loaders copy bytes 0-9, 11-13 and 15-17
into the shared 16-byte `OamSpritePart` (MenuGraphics_FinishSpriteLoad.c:45-48,
Efx_ReadOamSpriteResourcePayload.c:64-67, oam_sprite.h:8-23). The menu
renderer reads its shape, size, palette and transform flags
(SubOamBuffer.c:56-59). Each hardware OAM entry is eight bytes. The
fourth halfword stores one signed affine coefficient, with PA, PB, PC
and PD in four consecutive entries (sub_oam.h:7-13,
MenuGraphics_StartLowerSubDisplayTextTransition.c:47-55). One caller proves
the pairing of entries and readers: `MenuGraphics_LoadSubScreenBgAndObjResources`
loads entries 0xb, 0xf (palette), 0xc (character), 0xd, 0xe (tilemap) and
0x10 (sprite) (MenuGraphicsSubScreenMenuRuntime.c:155-169).

`check` classifies every entry by the one layout whose sizes add up to
the entry's exact size: in each language 18 palette, 63 character or
tilemap and 7 sprite entries (88), each matching exactly one layout;
`check` fails if one of the six proven entries (0xb-0x10) has another
layout; full byte coverage.

## Keyed-visual curves (icon_anim.pak)

`MenuGraphics_RunKeyedVisualTask` opens three entries of
`menu/icon_rom/icon_anim.pak` per visual variant (0-5 -> entries 3v,
3v+1, 3v+2; src/main/UnitActorStatusIconKeyedVisualRuntime.c:716-747) and reads
each as the scale, X-offset and Y-offset curves of one phase
(UnitActorStatusIconKeyedVisualRuntime.c:787, :673-678). The pak
has 21 entries; 18-20 are opened by no code found. Despite the pak name
these are animation curves, not graphics.

| offset | size | field | evidence |
|---|---|---|---|
| 0 | 1 | keyframe count n | UnitActorStatusIconKeyedVisualRuntime.c:651-654 |
| 1 | 3 | not read | UnitActorStatusIconKeyedVisualRuntime.c:652 (cursor + 4) |
| 4 + 8*k | 4 | tick, fx12 (stored >> 12) | UnitActorStatusIconKeyedVisualRuntime.c:658-659 |
| 8 + 8*k | 4 | value (fx12 scale or offset) | UnitActorStatusIconKeyedVisualRuntime.c:660-664 |

Three curves follow each other; `Curve_EvaluateChannel` interpolates them
(UnitActorStatusIconKeyedVisualRuntime.c:633-635). ROM: all 21 entries are exactly three curves (keyframe
counts (1,1,1), (2,1,2), (3,1,5), (6,8,10)).

## Checks

`python3 tools/ffta2sprite.py check` (exit 0 = no failures, no unaccounted
bytes); abridged output:

    anim table: 5004 bytes -> 38884, 324 rows x 119 animations
    unit sprites: 324 resources, 17642 animations, 149617 commands, 6947 frames (107 shown by no op-1 command)
      UnitSst bytes: entry header 73160, lz8 1297659, nodes 146320, pad 143517, trailer 2592
      frame tables (decoded): pieces 135956, records 55576
      UnitCg bytes: lz8 3333570, pad 10254
    atl: 261 files, image counts {5: 261}
    faces: 283 files (1 missing entries)
    nc: 4 languages, entries by layout {'palette': 72, 'bg': 252, 'sprite': 28}
    icon_anim: 21 entries (0-17 opened by the code)
    dst: 80 localized textures (20 names x 4 languages, 80 distinct files) parse
      35 texture-name symbols in the code, 16 shared-path names, all resolve to UI textures
      pc.bin files with the UI texture layout: 178, named by the code: 96
    unaccounted bytes: 0
    failures: 0

It checks: tree reachability, search order and the game's own walk for
every key; LZ8 sizes against the headers with no overrun; the anim-table
bits against the tree keys; command count against blob size; frame ids
below the frame count; palette windows inside the palette blob; piece
texels against the texel byte count; Cg streams against their sizes and
the entry; atl and face sizes against the pak's exact size. Tests:
`tools/tests/test_ffta2sprite.py` (synthetic files).

`python3 tools/ffta2sprite.py png [unit|atl|face|dst]` writes one sheet per
resource (all frames, palette from the first op-1 command that shows the
frame), per atl file (all five images), per face (the raw texture) and
per localized dst texture.

## Not covered

Effect sprites are specified in [efx.md](efx.md). Not traced here: the
fields of the menu sprite lists in nc.pak beyond their byte layout, the
names of the 82 unnamed UI-texture files, and the Obj_/UiObj_ sprite
paths, which were not opened.

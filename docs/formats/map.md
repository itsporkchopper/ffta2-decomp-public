# Battle maps: MapCtrl.bin, MapData, TexData, PlttData

A battle map is one record of `map/rom/MapCtrl.bin` plus one entry of each
of three idx/pak pairs (archive.md): `MapData` (geometry, tiles,
animations, environment), `TexData` (texels) and `PlttData` (palettes).
Tool: `tools/ffta2map.py` (`list`, `info N`, `fields`, `dump`, `check`).
`dump` writes parsed JSON and PNGs under `build/maps/` (never git); the
PNGs are for eyeballing, the pass/fail check is structural.
`python3 tools/ffta2map.py fields` prints every table below with its
evidence; the tool's tables and this document are the same data.

Source files below are in `src/main/` unless they say `src/itcm/`.

## Loading (MapResourceLoad.c)

`Map_StepResourceLoadState` (MapResourceLoad.c:85-263) runs the load as a
state machine on the map context (`gMapControl.context`, 0x1e8 bytes,
MapResourceLoad.c:288):

| state | action | line |
|---|---|---|
| 0-1 | load `map/rom/MapCtrl.bin` whole into `gMapControlData` (once) | :82, :89 |
| 3-4 | load `MapData.idx`, `TexData.idx`, `PlttData.idx` whole (once) | :103-109 |
| 5 | MapData entry `mapRecordIndex` (the MapCtrl record whose id matches the requested map, :337-349) into `mapDataBuffer` | :127-130 |
| 6 | TexData entry = sum of `textureEntryCount` over the records before this one | :138-153 |
| 7 | PlttData entry = sum of `paletteEntryCount` before, plus the palette variant when it is below this record's count | :162-174 |
| 8-9 | queue `textureTransferByteCount` (from MapCtrl) bytes of the texels to texture VRAM at `textureDestinationOffset` (0) | :178-193 |
| 10 | queue `paletteTransferByteCount` bytes to palette VRAM at `paletteDestinationOffset` (0x2e00); both buffers are freed after | :195-211 |
| 12 | `Map_InitializeResourceSectionsAndAnimations` walks the MapData sections | :221 |
| 13 | BACK section to `Scene3D_InitializeEnvironmentContext` | :225 |
| 15 | PANL section to `Map_InitializeTileBoundsAndHighlightGrid` | :237 |

The VRAM bases come from `Map_ResetViewAndRenderState.c:37-40` (texture
offset 0, texture limit 0x2a000, palette base 0x2e00, palette limit
0x1000). The loader prints `map/rom/Map%04d.bin/.tex/.pal` names
(:128, :146, :171) but never passes them on: every read is by entry
index. A texture/palette reload (`texturePaletteReloadRequested`) runs states
6-11 only; its texture read uses queue partition 5 and
`gMapAlternateTextureArchivePathStorage`, which is also
`map/rom/TexData.dat` (:148-149, :212-218). `Map_LoadControlFilesBlocking`
(:252-260) is the synchronous form of states 0-4.

The palette variant (`paletteVariantSelector`, context +4) is the first
request byte of `Map_RequestLoad` (:313-324), 0 by default.

## MapCtrl.bin

| offset | size | field | read at |
|---|---|---|---|
| 0x00 | 8 | magic `MapCtrl ` | unread |
| 0x08 | 4 | u32 0x100 | unread |
| 0x0c | 4 | u32 file size | unread |
| 0x10 | 1 | u8 0x14 (the record offset; the code uses the constant) | unread |
| 0x11 | 1 | u8 record count | MapResourceLoad.c:363 |
| 0x12 | 2 | padding | unread |
| 0x14 + 0x14*i | 0x14 | record i | MapResourceLoad.c:4-10, 13-18 |

| record offset | size | field | read at |
|---|---|---|---|
| 0x0 | 2 | u16 map id (the id `Map_RequestLoad` matches) | :341 |
| 0x2 | 1 | u8 TexData entry count | :142 |
| 0x3 | 1 | u8 PlttData entry count (palette variants) | :166, :170 |
| 0x4 | 4 | u32 texture transfer bytes | :180, :189 |
| 0x8 | 2 | u16 palette transfer bytes | :191, :201 |
| 0xa | 10 | padding (0 in all 89) | unread |

`gMapControlData` has three relocations, all in MapResourceLoad.c
(`Map_StepResourceLoadState`, `Map_LoadControlFilesBlocking`,
`Map_RequestLoad`; config/usa/arm9/relocs.txt, `to:0x0212eec0`).

## TexData and PlttData entries

Raw data, no header. A TexData entry is the texels the TEX descriptors
describe, uploaded from VRAM offset 0; a PlttData entry is BGR555 colours
uploaded to 0x2e00. Only the MapCtrl transfer counts decide how much is
uploaded; in the ROM every entry's size equals its count (`check`).
Two textures (records 26 and 27, 178176 and 180224 bytes) exceed the
0x2a000 limit; the loader does not test it, and
`Map_GetUnusedTextureMemoryRange.c:9` would return a negative remainder.

## MapData file

| offset | size | field | read at |
|---|---|---|---|
| 0x00 | 8 | magic `MapData ` | unread |
| 0x08 | 4 | u32 0x100 | unread |
| 0x0c | 4 | u32 file size | unread (equals the size in all 89) |
| 0x10 | 1 | u8 offset of the first section (0x20) | Map_InitializeResourceSectionsAndAnimations.c:26 |
| 0x11 | 1 | u8 section count | :45 |
| 0x12 | .. | padding to the first section | unread |

Each section starts with a 4-byte tag (Map_FindResourceSectionType.c:26)
and a u32 size that includes these 8 bytes; the next section follows
(Map_InitializeResourceSectionsAndAnimations.c:39). The tag's index in
`gMapResourceSectionTags` (0x0211cba8, 7 pointers; `check` reads it from
the ROM) is the slot in the map context (:33-41); an unknown tag is
skipped, a repeated one replaces the earlier pointer.

| slot | tag | context | readers (pointer loads, ROM disassembly) |
|---|---|---|---|
| 0 | `PRTS` | +0xf0 (layer view +0xd0) | Map_InitializeResourceSectionsAndAnimations, Map_SortLayerQuadsAndRemapAnimations, Map_DrawBatchedLayerQuads, Map_DrawLayerQuadsIndividually, Map_ProcessRuntimeState, Map_StartTextureAnimationRange, Map_ResetAndStopTextureAnimation |
| 1 | `PANL` | +0xf4 | Map_GetTileHeight, Map_GetMaskedTileFlags, Map_GetTileSlopeCodes, Map_IsTileCellValid, Map_SetCellFlags, Map_SetSavedTileHighBit, Map_ClearSavedTileHighBit, Map_CalculateFlaggedNeighborDepthOffset, Map_DrawLayers (to the two tile-geometry drawers), MapResourceLoad.c:253 |
| 2 | `TEX ` | +0xf8 (+0xd8) | Map_DrawBatchedLayerQuads, Map_DrawLayerQuadsIndividually |
| 3 | `PLTT` | +0xfc (+0xdc) | Map_DrawBatchedLayerQuads, Map_DrawLayerQuadsIndividually |
| 4 | `ANIM` | +0x100 (+0xe0) | Map_InitializeResourceSectionsAndAnimations, Map_SortLayerQuadsAndRemapAnimations, Map_ProcessRuntimeState, Map_FindTextureAnimationById, Map_Pause/ResumeAllTextureAnimations |
| 5 | `BACK` | +0x104 | MapResourceLoad.c:241 (scene3d-environment.md) |
| 6 | `CLIP` | +0x108 | Map_HasActiveRectangleCutouts, Map_GetRectangleCutoutCount, Map_GetActiveRectangleCutouts |

The reader list is every load of these offsets in the ROM disassembly of
the `Map*`, `MapCursor*` and `MapView*` functions, which include all 74
functions with a `gMapControl` relocation, and of the functions they pass
the section pointers to.
Sections in the ROM: 89 PRTS, PANL, TEX, PLTT; 87 BACK; 74 CLIP; 45 ANIM
(`check`, line `sections:`).

## PRTS: layer quads

| offset | size | field | read at |
|---|---|---|---|
| 0x08 | 2 | u16 quad count | Map_InitializeResourceSectionsAndAnimations.c:60; Map_SortLayerQuadsAndRemapAnimations.c:47 |
| 0x0a | 2 | u16 (0) | unread |
| 0x0c + 0x3c*i | 0x3c | quad i | |

A quad is a textured screen-space rectangle. Four vertices of 12 bytes,
then attributes:

| offset | size | field | read at |
|---|---|---|---|
| 12*k + 0 | 2 | vertex k: s16 x | Map_DrawBatchedLayerQuads.c:127; Map_DrawLayerQuadsIndividually.c:139 |
| 12*k + 2 | 2 | vertex k: s16 y | :128; :140 |
| 12*k + 4 | 2 | vertex k: s16 z; only vertex 0's is read, as the depth base | Map_SortLayerQuadsAndRemapAnimations.c:217-218; Map_DrawLayerQuadsIndividually.c:127-128 |
| 12*k + 6 | 2 | vertex k: s16 u (texels) | Map_DrawBatchedLayerQuads.c:124; Map_DrawLayerQuadsIndividually.c:136 |
| 12*k + 8 | 2 | vertex k: s16 v | :125; :137 |
| 12*k + 10 | 2 | u16 (0) | unread |
| 0x30 | 2 | u16 (nonzero in every quad) | unread |
| 0x32 | 1 | u8 TEX descriptor index | Map_DrawBatchedLayerQuads.c:75; Map_DrawLayerQuadsIndividually.c:92 |
| 0x33 | 1 | u8 PLTT descriptor index; sort key of individual quads | Map_DrawBatchedLayerQuads.c:76; Map_DrawLayerQuadsIndividually.c:93; Map_SortLayerQuadsAndRemapAnimations.c:117, 164-172 |
| 0x34 | 1 | u8 alpha (0-31), individual quads only | Map_DrawLayerQuadsIndividually.c:125 |
| 0x35 | 1 | u8 depth mode: 0 z+0x68, 1 z+0x48, 2 0x890, 3 0x20 | Map_SortLayerQuadsAndRemapAnimations.c:216-221; Map_DrawLayerQuadsIndividually.c:126-131 |
| 0x36 | 1 | u8 visibility group: the quad is skipped while bit n of the context's group mask is set | Map_DrawBatchedLayerQuads.c:95-96; Map_DrawLayerQuadsIndividually.c:99-100 |
| 0x37 | 1 | u8 translation z; sort key of batched quads | Map_SortLayerQuadsAndRemapAnimations.c:89, 140-147; Map_DrawBatchedLayerQuads.c:81-85 |
| 0x38 | 2 | u16: bit 0 drawn individually, bits 1-8 polygon id (`% 4 + 1`) | Map_SortLayerQuadsAndRemapAnimations.c:58, 70; Map_DrawLayerQuadsIndividually.c:151 |
| 0x3a | 2 | u16 vertex z, written at load before any read | Map_SortLayerQuadsAndRemapAnimations.c:216-221 |

Vertex order is top left, bottom left, bottom right, top right: the
bounds use vertex 0 and vertex 2 (Map_InitializeResourceSectionsAndAnimations.c:52-57,
Map_DrawBatchedLayerQuads.c:104-107), and the texture animation writes
the four UVs in that order (Map_ApplyTextureAnimationCoordinates.c:13-20).
In the ROM every quad is axis-aligned with one texel per unit (`check`:
`quads_axis_aligned`, `quads_texel_per_unit`, 24295 of 24295).

**Load-time changes.** `Map_SortLayerQuadsAndRemapAnimations` rewrites
the section in place (:60-146): batched quads (bit 0 clear) first, sorted
by translation z, then individual quads sorted by palette index. Both are
bubble sorts that swap only on `>`, so they are stable. It counts groups of
equal keys into fixed 8-entry arrays (:153-192; the ROM peaks at 2 and 5
groups), remaps the ANIM record quad indices from file order to sorted
order (:195-222), and fills +0x3a. Quad indices in the file are in file
order.

**Texture and palette binding.** The descriptors are bound per group, not
per quad: one TEX/PLTT pair for all batched quads, from the first sorted
batched quad (Map_DrawBatchedLayerQuads.c:74-76), and one pair per palette
group of individual quads (Map_DrawLayerQuadsIndividually.c:92-93). In
the ROM 9715 quads carry indices different from the pair bound for them,
but in every one of them the descriptors' contents are equal (`check`:
`quads_own_indices_not_bound=9715`, `quads_own_descriptor_contents_not_bound=0`).

## TEX: texture descriptors

| offset | size | field | read at |
|---|---|---|---|
| 0x08 | 1 | u8 descriptor count | unread (the code indexes without a bound) |
| 0x09 | 7 | padding | unread |
| 0x10 + 12*i | 12 | descriptor i | |

| offset | size | field | read at |
|---|---|---|---|
| 0x0 | 2 | u16 width in texels | MapTextureGeometry.c:16-27 |
| 0x2 | 2 | u16 height in texels | :29-41 |
| 0x4 | 1 | u8 format | :42-45, 51-53 |
| 0x5 | 1 | u8 (0) | unread |
| 0x6 | 2 | u16 (0) | unread |
| 0x8 | 4 | u32 offset added to the texture VRAM base (0 in all) | :49, 52 |

`Map_ConfigureTextureImageParameters` builds the standard NITRO
TEXIMAGE_PARAM word (register 0x040004a8, MapTextureGeometry.c:52):
address `>> 3`, the format in bits 26-28 unchanged (`gMapTextureFormatMap`
is the identity, :77), size codes from the lowest set bit of `width >> 3`
and `height >> 3` (8 << code texels, bits 20-22 and 23-25), texture
coordinates from the vertex (bit 30), and colour 0 transparent (bit 29)
exactly when the format is 4. The formats are the GX ones (GBATEK): 1
A3I5, 4 256-colour, 6 A5I3 occur in the ROM (15, 234 and 19
descriptors); all three use 8 bits per texel, so every descriptor of a map
reads the same bytes in a different format. Widths are 256 and heights 64
to 1024; the texels uploaded always fit inside the declared size.

## PLTT: palette descriptors

| offset | size | field | read at |
|---|---|---|---|
| 0x08 | 1 | u8 descriptor count | unread |
| 0x09 | 7 | padding | unread |
| 0x10 + 4*i | 4 | descriptor i: u8 format, u8 (0, unread), u16 byte offset | MapTextureGeometry.c:59-70 |

The palette base register (0x040004ac) gets `(0x2e00 + offset) >> 4`, or
`>> 3` for format 2, the standard PLTT_BASE units (MapTextureGeometry.c:67-69).
In the ROM a map has one 256-colour palette at offset 0 (74 maps), 16
(14) or 80 (1), plus A3I5 (32 colours) and A5I3 (8 colours) palettes at
other offsets; every descriptor's colours fit inside every palette
variant of its map (`check`). PlttData entries are 512 to 784 bytes.

## PANL: tile grid

| offset | size | field | read at |
|---|---|---|---|
| 0x08 | 1 | u8 width in tiles | Map_GetCell.c:19, 21; Map_InitializeTileBoundsAndHighlightGrid.c:30 |
| 0x09 | 1 | u8 height in tiles | Map_GetCell.c:20; Map_InitializeTileBoundsAndHighlightGrid.c:31 |
| 0x0a | 2 | u16 (0) | unread |
| 0x0c + 12*(x + w*y) | 12 | cell (x, y) | Map_GetCell.c:21 |

| offset | size | field | read at |
|---|---|---|---|
| 0x0 | 1 | u8 height | Map_GetTileHeight.c:12; Map_CalculateFlaggedNeighborDepthOffset.c:42 |
| 0x1 | 1 | u8 (nonzero in 11676 cells) | unread |
| 0x2 | 1 | bits 2-5: neighbour depth flags, tested under mask bits 0 and 1 of the caller | Map_CalculateFlaggedNeighborDepthOffset.c:22-32 |
| 0x3 | 1 | u8 (0) | unread |
| 0x4 | 4 | u32 tile flags (below) | Map_GetMaskedTileFlags.c:13 and others |
| 0x8 | 1 | half 0: bits 0-3 right-edge band mask, bits 4-7 depth-bias band mask | Map_DrawTileGeometry.c:45, 48; Map_DrawVisibleTileGeometry.c:90, 92 |
| 0x9 | 1 | half 1: the same | same lines |
| 0xa | 2 | u16 (0) | unread |

Bits 0-1 and 6-7 of byte 2 are unread (nonzero in 2002 cells). The game
writes the flags word at run time: bit 31 (`Map_SetCellFlags.c:13-17` via
`Map_SetCellHighBitInverted`) and bit 29 (`Map_SetSavedTileHighBit.c:12`,
`Map_ClearSavedTileHighBit.c:12`, from save data bit 0x80 in
`Map_ApplySavedTileHighBitState.c:17-20`).

Tile flags. `Map_GetMaskedTileFlags` returns `flags & 0x200f325f`
(Map_GetMaskedTileFlags.c:13), and `Map_GetTileInfo` returns that word with
the height and the slope codes (Map_GetTileInfo.c:16-21). Bits named here
are only those whose test traces to the tile flags in the Map code:

| bit | test | cells in the ROM |
|---|---|---|
| 0, 2, 3 | any set: outside the highlight bounds and the view fit (Map_IsTileAllowedForHighlightBounds.c:7, Map_FitViewToMapBounds.c:41) | 700, 357, 775 |
| 3 | set: outside the cursor bounds (Map_IsTileAllowedForCursorBounds.c:7); 2 or 3: not selectable (MapCursor_IsTileSelectable.c:10) | 775 |
| 0, 2, 3, 29 | any set: no movement profile may enter (Map_IsTileAllowedForMovementProfile.c:46) | |
| 9 / 4, 9 / 1, 4, 9 | blocked for movement profile 3 / 2 / any other but 4 (:50-65) | bit 1: 603, 4: 97, 9: 177 |
| 1 without 2 | profile 2 surface height - 16 (Map_GetMovementSurfaceHeight.c:51-62) | |
| 6 | sloped tile: slope code 1 (2 with bit 8), second code 3 with bit 7 (Map_GetTileSlopeCodes.c:14-18); 3- or 4-band tile geometry (Map_InitTileHighlightGeometry.c:24-36, Map_InitCursorTileGeometry.c:15-25); slope height (Map_GetSurfaceHeightAtWorldPosition.c:16) | 983 |
| 7, 8 | read raw by the lines above; masked off by `Map_GetMaskedTileFlags` | 494, 485 |
| 29 | saved state written at run time (above) | 0 |
| 31 | cell invalid (Map_IsTileCellValid.c:13) | 2238 (exactly the cells of height 0) |
| 13 | set: a unit actor standing on the tile gets instance flag 0x2000000, the per-tile vertex colour mode (UnitActor_UpdateInstanceTileVertexColorMode.c:6-7); the only tester | 597 |
| 1, 16, 17, 18, 19 | terrain an ability requires: ability record `conditionCode` 1 / 2 / 3 / 4 / 5 selects the bit, tested for the target tile (Ability_CheckTileRequirement.c:12-20, from Battle_CheckAbilityPlacementTile.c:11) and for the acting unit's own tile (Unit_CheckAbilityCondition.c:19-24, :44 through Unit_IsOnTileWithFlags). In the USA ROM code 1 is ability 424 and codes 2-5 are abilities 447-450, one each (sysdata table 4, record byte 0x0a; ability names are message 3000 + id, PartyMenu_BuildAbilityRows.c:92). Bits 16-19 have no other tester (grep for their masks over src/) | 6981, 3006, 2394, 7594 |
| 30 | no reader: outside the mask and no raw test | 11022 |

Many battle functions test `Map_GetMaskedTileFlags` or `Map_GetTileInfo`
results (25 source files call `Map_GetTileInfo`, 13 others
`Map_GetMaskedTileFlags`);
their bits are not attributed here because their tests mix the tile
flags with other values.

## ANIM: texture animations

| offset | size | field | read at |
|---|---|---|---|
| 0x08 | 1 | u8 animation count | Map_InitializeResourceSectionsAndAnimations.c:63, 84; Map_ProcessRuntimeState.c:61; Map_FindTextureAnimationById.c:33 |
| 0x09 | 3 | padding | unread |
| 0x0c + 4*i | 4 | u32 offset of definition i from the section start | Map_InitializeResourceSectionsAndAnimations.c:74; Map_SortLayerQuadsAndRemapAnimations.c:186 |

Definition:

| offset | size | field | read at |
|---|---|---|---|
| 0x00 | 1 | u8 id (what scripts name) | Map_FindTextureAnimationById.c:30 |
| 0x01 | 1 | u8 frame count | Map_InitializeResourceSectionsAndAnimations.c:77; Map_StartTextureAnimationRange.c:11-12 |
| 0x02 | 2 | u16 updates per frame | Map_InitializeResourceSectionsAndAnimations.c:78; Map_StepTextureAnimation.c:23 |
| 0x04 | 2 | u16 initial delay in updates | Map_InitializeResourceSectionsAndAnimations.c:79 |
| 0x06 | 2 | u16 record count | Map_ApplyTextureAnimationFrame.c:13; Map_SortLayerQuadsAndRemapAnimations.c:205 |
| 0x08 | 1 | u8 record stride | Map_ApplyTextureAnimationFrame.c:11; Map_SortLayerQuadsAndRemapAnimations.c:202 |
| 0x09 | 3 | padding | unread |
| 0x0c | 4 | u32 flags: bit 0 running from the start (clear: paused), bit 1 loops | Map_InitializeResourceSectionsAndAnimations.c:80; Map_StepTextureAnimation.c:16; Map_IsTextureAnimationLooping.c:8 |
| 0x10 | 2 | u16 offset of the records from the definition | Map_ApplyTextureAnimationFrame.c:5; Map_SortLayerQuadsAndRemapAnimations.c:187 |
| 0x12 | 2 | u16 (0) | unread |

Record (stride bytes each):

| offset | size | field | read at |
|---|---|---|---|
| 0x0 | 2 | u16 quad index (file order; remapped at load) | Map_ApplyTextureAnimationCoordinates.c:8, 10 |
| 0x2 | 2 | u16 (0) | unread |
| 0x4 + 4*f | 4 | frame f: s16 u, s16 v of vertex 0 | Map_ApplyTextureAnimationCoordinates.c:9, 13-20 |

A frame moves the quad's texture rectangle to (u, v), keeping its size
(Map_ApplyTextureAnimationCoordinates.c:11-20). `Map_StepTextureAnimation`
advances one frame every `updates per frame` updates and wraps to the first
frame of the range only when bit 1 is set (:18-26). The game writes bit 1
at run time (Map_SetTextureAnimationLoopEnabled.c:8). In the ROM: 274
definitions of 0x14 bytes, records right after them (offset 0x14), stride
always 4 + 4 * frames, flags 3 (256) or 1 (18), 3808 records, 15801
frames, every frame inside the loaded texels.

## BACK: environment selection

See [scene3d-environment.md](scene3d-environment.md) for what the
records select. Layout as read:

| offset | size | field | read at |
|---|---|---|---|
| 0x08 | 1 | u8 record count | Scene3D_InitializeEnvironmentContext.c:82 |
| 0x09 | 3 | padding | unread |
| 0x0c + 8*i | 8 | u8 palette variant key, u8 request key, u16 weather id, u16 backdrop id, u8 third key, u8 (0, unread) | Scene3D_InitializeEnvironmentContext.c:87-89; Scene3D_UpdateWeatherAndBackdropState.c:51-76 |

## CLIP: rectangle cutouts

| offset | size | field | read at |
|---|---|---|---|
| 0x08 | 1 | u8 rectangle count | Map_GetRectangleCutoutCount.c:9; Map_HasActiveRectangleCutouts.c:11 |
| 0x09 | 3 | padding | unread |
| 0x0c + 8*i | 8 | s16 min x, min y, max x, max y | src/itcm/Graphics_SubtractRectsFromColorQuad.c:32-55 |

`Map_GetActiveRectangleCutouts` returns the rectangles (+0xc) while the
context flag is set (Map_SetRectangleCutoutsEnabled.c); the weather and
backdrop drawers cut them out of their quads
(Scene3D_DrawBackdropGradient.c:220-221, Scene3D_DrawEnvironmentTextureElements.c:224-226).
`EfxMapController.c:68-70` only sizes a buffer by the count.

## Checks

`python3 tools/ffta2map.py check` (exit 0, 0 failing):

- 89 maps: MapCtrl records = MapData entries = TexData entries = 89,
  PlttData 138 = sum of the palette counts (49 maps have 2 variants).
  Every TexData/PlttData entry equals its MapCtrl transfer count
  (8466432 and 72464 bytes).
- Section tags read from the ROM: `PRTS PANL TEX  PLTT ANIM BACK CLIP`.
  Every file's sections end exactly at its size.
- MapData bytes: 1728380 = read 1219958 + unread 459832 + overwritten
  48590 (+0x3a) + gap 0. The unread bytes by field are printed (largest:
  quad vertex u16 and z of vertices 1-3, quad +0x30, cell +1 and +0xa).
- MapCtrl.bin: 1800 bytes, read 891, unread 909.
- 24295 quads (23779 batched, 516 individual), 13914 cells, 274
  animations, 475 BACK records, 111 CLIP rectangles. Every TEX/PLTT index
  in range, every visibility bit < 64 (`Map_SetQuadGroupVisible.c:8` takes
  0-63), at most 2 batched and 5 individual groups, every quad UV and
  animation frame inside the loaded texel rows, TEX and PLTT formats
  equal for every quad, every PLTT descriptor's colours inside every
  palette variant.

`python3 tools/ffta2map.py dump` writes `build/maps/json/mapNN.json` and,
per palette variant, `png/mapNN_tex_vV.png` (texels as 256-colour) and
`png/mapNN_vV.png` (quads painted in the game's submission order with the
bound descriptors). `tools/extract_assets.py` writes the same files under
`maps/`.

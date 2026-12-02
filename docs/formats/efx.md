# EFX effect resources (.efx)

Battle, event, map and title effects are `.efx` files: a magic, then
length-prefixed chunks that either carry effect-VM records (nodes,
elements, transforms, sequences) or resource payloads (textures, sprite
frames, sprite sequences, OAM sprites, meshes, BG3 screens, colour
transfers). This document covers the container byte for byte, the graphics
payloads field by field, the node, element and transform records (their
curve descriptors, from the `*_RelocateByKind` functions, and the scalar
fields their readers use), and the sequence-command entries (node
activations and timed events, read by the `EfxCommand_*` playback
functions).

Tool: `tools/ffta2efx.py` (`check`, `list`, `info ID`, `records ID
[--curves]`, `png`). Texture
previews go to `build/efx/` (and `build/assets/efx/` from
`tools/extract_assets.py`), never to git. Statistics come from
`python3 tools/ffta2efx.py check` on the USA ROM.

## Files and loaders

`Efx_GetResourceFileSize` and `Efx_ReadCommonResource` build the paths
(src/main/Efx_GetResourceFileSize.c:23-57, Efx_ReadCommonResource.c:12-29;
strings at the named symbols):

| kind | path | symbols |
|---|---|---|
| 0 | `effect/common/c_all.efx` | `gEfxCommonAllResourceFilePath` |
| 1 | `effect/event/e%03u.efx` | `gEfxEventResourcePathPrefix`, `gEfxEventResourceFilenameFormat` |
| 2 | `effect/map_common/a%03u.efx` | `gEfxMapCommonResourcePathPrefix` |
| 3, 5 | `effect/magic/m%03u.efx` | `gEfxMagicResourcePathPrefix` |
| 4 | `effect/common/%s/c_all_worldmap.efx`, %s = Language_GetResourceCode | `gEfxWorldMapCommonResourcePathFormat` |
| 6 | `effect/common/%s/c_all_auction.efx` | `gEfxAuctionCommonResourcePathFormat` |
| 7 | `effect/common/c_all_title.efx` | `gEfxTitleCommonResourceFilePath` |
| 8 | `effect/titleloop/%s/t%03u.efx` | `gEfxLocalizedTitleLoopDirectoryFormat`, `gEfxTitleLoopSizeQueryFileNameFormatStorage` |

The loaded file goes to `Efx_ParseResource(buffer, size)`
(EfxCommon_LoadDefaultResources.c:24, EfxCommon_LoadResourceBundle.c:18,
EfxPoolResourcePlaybackRuntime.c:742, EfxMap_ImportLoadedResource.c:34). The ROM
has 421 pc.bin files that start with `EFX`, all version 10. 420 of them
are reached by at least one of the paths above (`check`); the one that
is not is pc.bin file 590.0. Because pc.idx hashes paths into 1024
buckets (archive.md), which path names which file is a candidate list,
not proof (`ffta2efx.py list`).

## File header

| offset | size | field | evidence |
|---|---|---|---|
| 0 | 8 | magic `EFX0010\0` (also accepted: `EFX0009`, `EFX0008`; anything else: return 0) | Efx_ParseResource.c:40-49 (strcmp with `gEfxVersion10Magic` etc.) |
| 8 | 4 | no reader found; float 1.0 (0x3f800000) in all 421 | |
| 12 | 4 | no reader found; the file size in all 421 | |
| 16 | .. | chunks up to the end of the buffer | Efx_ParseResource.c:50-53, :250-253 |

The loaders pass the buffer and the file size from FileEntry to the
parser and read nothing else from it (EfxCommon_LoadDefaultResources.c:17-24,
EfxCommon_LoadResourceBundle.c:11-18, EfxPoolResourcePlaybackRuntime.c:742,
EfxMap_ImportLoadedResource.c:34; `Efx_GetLoadBuffer` has no other
caller), and `Efx_ParseResource` starts at +16, so +8 and +12 have no
reader in these functions.

## Chunk

| offset | size | field | evidence |
|---|---|---|---|
| 0 | s32 | chunk length, header included; the next chunk starts here + length | Efx_ParseResource.c:60, :251 |
| 4 | u16 | class: only 0x100 is parsed (0x101-0x103 are skipped) | Efx_ParseResource.c:61; Efx_ParseResourceChunk.c:9-17 |
| 6 | u16 | type | Efx_ParseResource.c:63; Efx_ParseResourceCommand.c:21 |
| 8 | u32 | offset word: stored in `gEfxResourceRelocationBaseScratch` and added to the record pointer by the relocation functions | Efx_ParseResourceChunk.c:6-8; Efx_ParseResource.c:83; EfxNodeResource_Bind.c:13; EfxElementResource_Copy.c:15; EfxSequenceResource_CopyCommandEntry.c:12 |
| 12 | length - 12 | body, by type | Efx_ParseResourceCommand.c:21-52 |

Two parse paths read the same chunks. Resource groups of type 0 and 2 use
"bound" blocks: runs of consecutive 0x800, 0xa00, 0x700 or 0x6xx chunks
are copied into one block and bound in place
(Efx_ParseResource.c:54-56, :61-242). Every other group (the effect pool
uses type 1, EfxPoolResourcePlaybackRuntime.c:739) sends each chunk through
`Efx_ParseResourceCommand`, which copies records out
(Efx_ParseResourceChunk.c:10-11). The common files are loaded with type
2 (EfxCommon_LoadDefaultResources.c:20-24, EfxCommon_LoadResourceBundle.c:14-18,
group type copied by Efx_CreateResourceGroup,
EfxInstanceResourceRuntime.c:535-543), map effects with type 3
(EfxMap_ImportLoadedResource.c:27-29). The byte layout below is the one
both paths bound and read; where they read different bytes it says so.

The 0x600 slot on the bound path: the block sizes each 0x600 chunk as
0x7c bytes, copies the whole chunk and fills `0x7c - length` bytes after
it (Efx_ParseResource.c:172, :195-199), but every 0x600 chunk in the ROM
is 0xb0 bytes, including the 31 in each common file this path parses
(`c_all.efx` has 9). The count is then 0xffffffcc. `MI_CpuFill8`
(src/main/MI_CpuFill8.s) takes it unsigned: its word loop ends at
`start + (count & ~3)`, which wraps to 0x34 bytes below the start, so the
do-while stores one word and exits, and the halfword and byte tails see
`count & 3 = 0`. The fill writes one zero word at slot + 0xb0.
In all 949 stock cases, a 0x610 follows at slot + 0x7c. Its 0x20-byte copy
overwrites the first 0x20 bytes of the overlap. Binding clears the entry
table from +0x24 in the 0x610 slot. The four transform-ID bytes between
the copy and the entry table retain zero from the preceding 0x600.
The first common-file parse produced 31 single-word fills after the
0xb0-byte copies in the emulator trace (`play.py watch` on main RAM,
writes with lr in Efx_ParseResource, smoke movie frame 240, 2026-11-28).

The 0x610 slot on the bound path: the block gives each 0x610 chunk
`0x64 - (16 - n) * 4` = 0x24 + 4n bytes, n = command header byte 3 (the
entry limit, 0 = 16), in the sizing pass, the copy pass and the bind pass
alike (Efx_ParseResource.c:173-176, :200-203, :226-228). Inside the slot the
chunk header is at +0, the command at +0x10 (body + 4): its 4-byte header,
16 bytes of transform ids at +0x14, then the entry-pointer table at +0x24
(command + 0x14), n words, which ends the slot exactly.
`EfxSequenceResource_BindCommandDescriptor` zeroes those n words
(EfxSequenceResource_BindCommandDescriptor.c:10-12) and
`EfxSequenceResource_BindCommandEntry` fills them
(EfxSequenceResource_BindCommandEntry.c:14), so the zeroing stays inside
the slot. The copy pass copies the whole chunk to the slot start
(Efx_ParseResource.c:195) and does not fill the rest: every 0x610 chunk in
the ROM is 0x20 bytes (slot + 0x00 to + 0x20) and every slot is 52, 68, 84
or 100 bytes (n = 4, 8, 12, 16: 1505, 518, 235, 107 chunks), so slot + 0x20
to + 0x24 keeps its preceding contents. Those 4 bytes are transform ids
12-15, read only when the id count (header byte 2) exceeds 12. The count is
at most 4 in the ROM. The copy includes any bytes after the counted ids.
The copy path instead allocates a 0x54-byte command (4-byte
header, 16 ids, 16 entry pointers, EfxCommandResource_GetOrCreate.c:18-21) and
clears its 16 pointers (EfxCommandResource_Init.c:9-18). Both layouts need
at most 16 transform ids (more would overwrite the entry table) and, bound,
a chunk no longer than its slot (a longer one would spill into the next
slot and, for the last chunk of a run, past the block). `check` fails on
either; neither occurs.

ROM: every chunk is class 0x100, every length is a multiple of 16. Types
present: 0x600 (949), 0x610 (2365), 0x620 (9316), 0x700 (990), 0x800
(7678), 0xa00 (6716), 0xb00 (5213). The parser also handles 0x401
(a 4x4 matrix), 0x500-0x540 (table clears, unlink by key), 0x601/0x611
(releases), 0x900, 0x1000 and 0x5000 (Efx_ParseResourceCommand.c:22-52);
none occurs in the ROM.

## VM record chunks (0x800 node, 0xa00 element, 0x700 transform)

| body offset | size | field | evidence |
|---|---|---|---|
| 0 | 2 | resource id (table slot; 0x700 uses the low byte) | EfxNodeResource_Copy.c:10-12; EfxElementResource_Copy.c:8-12; EfxTransformResource_Copy.c:14-16 |
| 2 | 1 | kind selector | same lines; EfxNodeResource_Bind.c:10; EfxElementResource_Bind.c:9-11; EfxTransformResource_Bind.c:9 |
| 3 | 1 | not read; 0 in all | |
| 4 | length - 16 | the record, copied whole (`payloadBytes` = length - 16) or bound in place | EfxNodeResource_Copy.c:14; EfxElementResource_Copy.c:14; EfxTransformResource_Copy.c:18; the Bind functions |

The chunk's offset word splits the record into a fixed part (offset 0 to
the offset word) and a pool (the rest). Both paths call the relocator
with `record + offset word` (EfxNodeResource_Bind.c:13,
EfxNodeResource_Copy.c:15, EfxElementResource_Bind.c:14,
EfxElementResource_Copy.c:15, EfxTransformResource_Bind.c:12-13,
EfxTransformResource_Copy.c:19-20), and the relocator adds it to the two table
offsets of every curve descriptor in the fixed part
(Curve_RelocateChannelTables.c:6-7). Table offsets are therefore relative
to the pool, and the pool holds only curve tables and the 16-byte chunk
padding (`check`: node 5129728 + 761344 bytes, element 2409936 + 1265840,
transform 316576 + 81008; 2035248 table bytes, every byte of every pool
either a table or end padding).

The id and kind are also stored inside the fixed part: node +0x220/+0x222,
element +0x42/+0x44, transform +0x9c/+0x9e. The bound path writes the
chunk header's values there before relocating (EfxNodeResource_Bind.c:10-11,
EfxElementResource_Bind.c:11-12, EfxTransformResource_Bind.c:9-10). The
copy path has Allocate write them (EfxNodeResource_Allocate.c:26-27,
EfxElementResource_Allocate.c:23-24, EfxTransformResource_Allocate.c:25-26)
and then copies the whole record over them (EfxNodeResource_Copy.c:14,
EfxElementResource_Copy.c:14, EfxTransformResource_Copy.c:18), so the
relocator dispatches on the file's own bytes
(EfxNodeResource_RelocateByKind.c:16, EfxElementResource_RelocateByKind.c:18,
EfxTransformResource_Relocate.c:5). In all 15384 ROM records they equal the
header (`check` fails otherwise). Tables: nodes and elements have 128 slots
(0x200-byte pointer tables, EfxNodeResource_InitTable.c:9,
EfxElementResource_InitTable.c:8), transforms 32 (0x80 bytes,
EfxTransformResource_InitTable.c:8-11); the id indexes the table without a
bound check on the bound path (EfxNodeResource_Bind.c:12), and Allocate
treats id 0 as "first free slot" (EfxNodeResource_Allocate.c:18-34). ROM ids:
node and element 1-127, transform 1-31, none 0.

Each kind's offset word is the relocator's end rounded up to 16 (`check`
fails otherwise). The bytes between the relocator's end and the offset word
have no reader found and hold stale non-zero bytes in many records (node
38024 bytes, element 56320, transform 816).

### Curve descriptor (16 bytes)

The building block of every record. Relocated by
`Curve_RelocateChannelTables` / `Curve_RelocateLinearChannelTables`
(identical code); evaluated by `Curve_EvaluateChannel` (fx12 variation,
`Rand_NextBelow`) or `Curve_EvaluateLinearIntegerChannel` (integer
variation, `Rand_NextBelowForEffects`). The tables below say "chan" or
"lin" for the evaluator the readers use.

| offset | size | type | field | meaning | reader |
|---|---|---|---|---|---|
| 0 | 4 | s32 | table 0 offset | pool offset of the base table; pointer after relocation | Curve_RelocateChannelTables.c:6; Curve_EvaluateTrack.c:12 |
| 4 | 4 | s32 | table 1 offset | pool offset of the variation table | Curve_RelocateChannelTables.c:7; Curve_EvaluateTrack.c:12 |
| 8 | 2 | u16 | loop length 0 | if non-zero and x > it, x = x mod it before table 0 | Curve_EvaluateTrack.c:13-16 |
| 10 | 2 | u16 | loop length 1 | the same for table 1 | Curve_EvaluateTrack.c:13-16 |
| 12 | 1 | u8 | count 0 | points in table 0: 0 = value 0, 1 = that point's value, more = interpolated | Curve_EvaluateChannel.c:10-16 |
| 13 | 1 | u8 | count 1 | points in table 1: 0 = no variation | Curve_EvaluateChannel.c:17-24 |
| 14 | 2 | u16 | variation mode | bits 4-7: how table 1's value v varies the base b: 0 none, 1 b + rand(v), 2 b - rand(v), 3 b + rand(2v) - v, 4 b + b*rand(v)/4096 (integer: b*rand(v) + b), 5 b + rand(v - b); bits 0-3 and 8-15 no reader found, 0 in all | Curve_ApplyRandomVariation.c:9-35; Curve_ApplyIntegerRandomVariation.c:9-35 |

A table is `count` points of (s32 key, s32 value).
`Curve_EvaluateTrack` returns the value of the first point whose key equals
x, interpolates linearly from the previous point to the first point with a
greater key, and returns the last value past the end
(Curve_EvaluateTrack.c:17-33). It relies on keys ascending strictly (equal
neighbours divide by zero, :31-32) and on the first key not exceeding x
(else the previous point is uninitialised); grouped vectors call it even
for one point (Curve_EvaluateVector.c:26-27). `check` fails on a table
whose keys do not ascend strictly or whose first key is above 0: none in
the ROM (176724 descriptor tables; the first key is 0 except 17 negative
ones). x is the owner's whole
tick counter (node, element or transform). ROM: variation modes 0 x5,
1 x387348, 2 x180, 3 x2527, 4 x1, 5 x1136; loop lengths are set in 838
table-0 and 8 table-1 cases; every table of a descriptor with a non-zero
count lies inside its pool (`check` fails otherwise), and several
descriptors share tables.

Vector group (0x34 bytes, `Curve_RelocateVectorTables.c:7-10`,
`Curve_EvaluateVector`):

| offset | size | field | meaning | reader |
|---|---|---|---|---|
| 0, 0x10, 0x20 | 16 each | x, y, z descriptors | | Curve_EvaluateVector.c:98-100 |
| 0x30 | 1 | modes | bit 0 share base, bit 1 share variation, bits 2-3 value mode: 0 = (0, 0, 0), 1 = (0x1000, 0x1000, 0x1000), 2-3 = evaluate | Curve_EvaluateVector.c:16-24 |
| 0x31 | 1 | base grouping | which components share table 0 (0-3) when bit 0 is set | Curve_EvaluateVector.c:31-48 |
| 0x32 | 1 | variation grouping | which components share one random sample (0-3) when bit 1 is set | Curve_EvaluateVector.c:54-90 |
| 0x33 | 1 | no reader found; 0 in all | | |

ROM: value mode 0 x53773, 1 x9760, 2 x15770; bits 0-1 are 1, 2 or 3 in
6196 groups; bytes 0x31 and 0x32 are 0 in all.

Colour group (0x44 bytes, `Curve_RelocateColorTables.c:6-10`,
`Curve_EvaluateColorChannels`): four "lin" descriptors (red, green, blue,
alpha; each result clamped to 0x1f, :80-87), then byte 0x40: bit 0 share the
red base for red, green and blue, bit 1 share one random sample
(Curve_EvaluateColorChannels.c:34-65); 0x41-0x43 no reader found, 0 in all.
ROM: byte 0x40 is 1 in 8 groups.

### Node record (0x800)

Read through the node instance (+0xec, set by EfxNode_Initialize.c:94),
the element instance (+0xc, EfxElement_InitializeCommonState.c:23) and the
node table (EfxNode_ActivateFromResources.c:19,
EfxNode_ProcessActivationSlots.c:27, EfxCommand_EnsureNodeTransformTree.c:18).
"Emission" is one new element; the emitter kinds (byte 0x222) place it.

| offset | size | type | field | meaning | reader |
|---|---|---|---|---|---|
| 0x00 | 16 | lin | emission count | elements per emission | EfxNode_Update.c:95; EfxNode_ActivateFromResources.c:34 |
| 0x10 | 16 | lin | emission interval | ticks between emissions; a child's repeat interval | EfxNode_Update.c:93; EfxNode_ProcessActivationSlots.c:27 |
| 0x20 | 16 | lin | element lifetime | ticks; 0 = no limit | EfxElement_InitializeCommonState.c:107; EfxElement_UpdateCommonState.c:28 |
| 0x30, 0x40, 0x50 | 16 each | chan | element motion values 0-2 | copied to the element (+0x34/+0x38/+0x3c); multiply / add to the element's channels 0x00, 0x10, 0x20 | EfxNode_EmitElement.c:56-58; EfxElement_UpdateCommonState.c:44-47 |
| 0x60 | 16 | chan | emission speed | length of the emission vector | EfxNode_EvaluateSingleDirectionEmission.c:30; EfxNode_EvaluateBoxEmission.c:45 (and every emitter) |
| 0x70 | 0x34 | vec | emission position | offset added to the emitted position | EfxNode_Update.c:47; EfxNode_EvaluateSingleDirectionEmission.c:28; EfxNode_EvaluateBoxEmission.c:122 |
| 0xa4 | 0x34 | vec | emission rotation | rotation angles of the emission frame | EfxNode_EvaluateSingleDirectionEmission.c:31; EfxNode_EvaluateBoxEmission.c:38 |
| 0xd8, 0x10c | 0x34 each | vec | position delta step, step change | element motion per tick | EfxNode_EmitElement.c:59-62 |
| 0x140, 0x174 | 0x34 each | vec | base rotation, rotation step | node +0x276 bit 0: step times the emission index added once instead | EfxNode_EmitElement.c:63-75 |
| 0x1a8 | 0x34 | vec | base scale | | EfxNode_EmitElement.c:76 |
| 0x1dc | 0x44 | colour | colour modulation | taken by elements with element +0x49 bit 1 | EfxNode_EmitElement.c:78; EfxElement_InitializeCommonState.c:116 |
| 0x220 | 2 | u16 | id | | EfxNodeResource_Bind.c:11; EfxNode_Initialize.c:93 |
| 0x222 | 1 | u8 | kind | emitter, below | EfxNodeResource_RelocateByKind.c:16; EfxNode_EvaluateEmissionState.c:17 |
| 0x223 | 1 | u8 | transform binding mode | 2, 5: transform +0x226 transforms the tracked emission position; 7: the source element's transform; 3, 4, 5, 8, 11: attachment applied to the emitted position; 2, 6, 7, 9, 10: how elements bind their transform; >= 2 with +0x226: the command creates that transform; source-element offset rules 0, 2, 7 | EfxNode_Update.c:48-64; EfxNodeResource_ApplyAttachmentTransform.c:15-44; EfxElement_InitializeCommonState.c:34-104; EfxNode_EvaluateEmissionState.c:36-53; EfxNode_GetSourceTransformId.c:12-20; EfxCommand_EnsureNodeTransformTree.c:8-11 |
| 0x224 | 2 | u16 | no reader found | varies; in the ROM 0 or an element id defined in the same file (7343 of 7678). `python3 tools/offscan.py 0x224 --width 2` (ARM loads of that displacement in arm9 and every overlay, direct or after `add rA, rB, #K`) finds two, an element-instance field (EfxElementSceneColor.c:299) and an instance word through a global pointer (EfxSequence_Update.c); `offscan.py 0x252 --width 2` finds both readers of +0x252 (EfxNode_Initialize.c:92, EfxNode_ActivateFromResources.c:21). Thumb code and register-offset loads are not scanned (unproven) | |
| 0x226 | 2 | u16 | transform resource id | 0 = none; indexes the 32-slot transform table | EfxNode_Update.c:52; EfxNodeResource_ApplyAttachmentTransform.c:14; EfxElement_InitializeCommonState.c:37; EfxTransform_Create.c:11 |
| 0x228 | 16 | u16[8] | activation node ids | child node per slot; also walked for transforms | EfxNode_ProcessActivationSlots.c:27, :39; EfxCommand_EnsureNodeTransformTree.c:17-18 |
| 0x238 | 8 | u8[8] | activation kinds | 0 off; 1 once when the element's tick count reaches the threshold; 2 every child interval (element updates); 3 when the element dies; other values activate on every call (no case) | EfxNode_ProcessActivationSlots.c:15-38; EfxElement_UpdateCommonState.c:29, :93 |
| 0x240 | 16 | s16[8] | activation thresholds | ticks | EfxNode_ProcessActivationSlots.c:20, :30 |
| 0x250 | 1 | | no reader found | 0x80 in all | |
| 0x251 | 1 | u8 | rotation order | passed to Mtx_BuildFromRotation | EfxNode_EvaluateSingleDirectionEmission.c:35; EfxNode_EvaluateBoxEmission.c:46 (and every emitter) |
| 0x252 | 2 | u16 | element capacity | element pool size; 0 = the node never activates | EfxNode_Initialize.c:92; EfxNode_ActivateFromResources.c:21 |
| 0x254 | 16 | | no reader found | 0 except +0x25f = 0x44 in all and +0x25a/+0x25b (kind 2 only) | |
| 0x264 | 1 | bits | modes | bits 0-1 element order: 0 draw head to tail, else tail to head; 2 = new elements go to the tail half the time; bits 2-3 and 6-7: direction tracking when bits 2-3 = 2 or bits 6-7 = 3, and per-emitter rotation / basis modes; bits 4-5 per-emitter sampling mode (no reader for kind 1, where they are set in 453 records) | EfxNode_DrawElements.c:11; EfxNode_EmitElement.c:25, :42; EfxNode_Update.c:46; EfxNode_EvaluateBoxEmission.c:48, :53, :124 |
| 0x265 | 1 | bits | flags | bits 0-4, when emitted from a source element: add its position delta and steps (0), scale / add its motion values (1), add its rotation and rotation step (2), multiply by its scale (3), multiply by its colour (4); bit 5 normalise the emission vector before scaling; bits 6-7 box vertical origin, cylinder axial sampling (no reader for kinds 1, 2, 3, 7, where they are set in 4, 3, 13, 5 records) | EfxNode_ApplySourceElementState.c:9-38; EfxNode_EvaluateBoxEmission.c:111, :142; EfxNode_EvaluateCylindricalEmission.c:73 |
| 0x266 | 16 | u16[8] | activation element ids | element resource per slot | EfxNode_ProcessActivationSlots.c:39; EfxNode_ActivateFromResources.c:22-24 |
| 0x276 | 1 | bits | flags 2 | bit 0: rotation step times emission index | EfxNode_EmitElement.c:65 |
| 0x277 | 5 | | no reader found | 0 in all | |

Emitter kinds (EfxNode_EvaluateEmissionState.c:17-34; extra descriptors from
EfxNodeResource_Relocate*Tables.c):

| kind | emitter | record | relocator end | extra groups | ROM |
|---|---|---|---|---|---|
| 0 | none: position and delta zero | 0x280 | 0x27c | | 854 |
| 1 | single direction | 0x280 | 0x27c | | 5577 |
| 2 | planar radial | 0x320 | 0x314 | 0x27c base radius, 0x28c radius, 0x29c y rotation range (chan); 0x2ac radial rotation, 0x2e0 scale (vec) (EfxNode_EvaluatePlanarRadialEmission.c:39-46) | 139 |
| 3 | spatial radial | 0x340 | 0x338 | 0x27c, 0x28c radii (chan); 0x29c rotation variation, 0x2d0 position rotation, 0x304 scale (vec) (EfxNode_EvaluateSpatialRadialEmission.c:39-46) | 655 |
| 4 | box | 0x320 | 0x318 | 0x27c dimensions, 0x2b0 rotation, 0x2e4 scale (vec) (EfxNode_EvaluateBoxEmission.c:39-44) | 11 |
| 5 | cylindrical | 0x330 | 0x324 | 0x27c, 0x28c radii, 0x29c y rotation range, 0x2ac axial offset (chan); 0x2bc rotation, 0x2f0 scale (vec) (EfxNode_EvaluateCylindricalEmission.c:40-48) | 75 |
| 6 | random-angle radial | (0x330) | 0x324 | as kind 5, ranges x and z (EfxNode_EvaluateRandomAngleRadialEmission.c:45-53) | not in the ROM |
| 7 | discrete radial | 0x310 | 0x304 | 0x27c radius (chan), 0x28c step count (lin); 0x29c rotation, 0x2d0 scale (vec) (EfxNode_EvaluateDiscreteRadialEmission.c:47-53) | 367 |
| 8 | point table | (0x3b0) | 0x3a4 | 0x27c rotation, 0x2b0 scale (vec), 0x2e4 table selector (chan); 0x2f4 u8[32] mesh numbers resolved to pointers at 0x324 (EfxNodeResource_RelocatePointTableEmissionTables.c:17-29; EfxNode_EvaluatePointTableEmission.c:63-95) | not in the ROM |

### Element record (0xa00)

Read through the element instance (+0x10, EfxElement_InitializeCommonState.c:25)
and the node instance (+0xf0). Kinds with a handler: 0, 2, 5, 0xa2, 0xd,
0xe, 0xd2, 0xd4, 0xd5, 0xd6, 0xf, 0x10 (EfxElementResource_RelocateByKind.c:18-33,
EfxNode_Initialize.c:107-119, EfxElement_InitializeByKind.c:11-25); kinds
1, 3, 4 and 6-12 have no relocator, no element pool and no initializer,
and none occurs in the ROM.

Common part (every kind, EfxElementResource_RelocateBaseChannels.c):

| offset | size | type | field | meaning | reader |
|---|---|---|---|---|---|
| 0x00 | 16 | chan | motion channel 0 | m = node value 0 times this (fx12); per tick, if m is non-zero, delta = (delta * (m - d) + step) / m + vertical, else delta += step | EfxElement_UpdateCommonState.c:44, :52-65 |
| 0x10 | 16 | chan | motion channel 1 | plus node value 1, divided by -10: the vertical term above | EfxElement_UpdateCommonState.c:47, :53 |
| 0x20 | 16 | chan | motion channel 2 | plus node value 2: d above | EfxElement_UpdateCommonState.c:46, :52 |
| 0x30 | 16 | lin | draw control value | value for the draw control code; sprites: alpha percentage when the code (0x49 bits 5-7) is non-zero; meshes: always an alpha percentage (EfxElement_UpdateMeshCurvesAndTransform.c:37-38) | EfxElement_DrawSpriteResource.c:74; EfxElement_UpdateSpriteCurvesAndTransform.c:36-40; EfxElement_DrawMeshComponents.c:177 |
| 0x40 | 2 | u16 | evaluation modulus | with 0x47: element tick = ticks mod this | EfxElement_UpdateCommonState.c:38-39 |
| 0x42 | 2 | u16 | id | | EfxElementResource_Bind.c:12 |
| 0x44 | 1 | u8 | kind | >= 0xa0 skips the motion integration | EfxElementResource_RelocateByKind.c:18; EfxElement_InitializeCommonState.c:125; EfxElement_UpdateCommonState.c:43 |
| 0x45 | 2 | | no reader found | 0 in all | |
| 0x47 | 1 | u8 | wrap ticks | | EfxElement_UpdateCommonState.c:38 |
| 0x48 | 1 | u8 | rotation order | | EfxElement_UpdateSpriteCurvesAndTransform.c:58; EfxElement_UpdateMeshCurvesAndTransform.c:40; EfxElement_DrawSpriteResource.c:73 |
| 0x49 | 1 | bits | flags | bit 1 take the node colour; bits 2-3 multiply by the base scale, add the base rotation (read for kinds 2, 5, 0xd, 0xe, 0x10: also EfxElement_UpdateMeshCurvesAndTransform.c:25-28, EfxElement_EvaluateBg3Curves.c:33-36, EfxElement_UpdateOamSpriteCurves.c:38-43, EfxElement_UpdateDualScreen3DState.c:35-38); bits 5-7 draw control code; bit 0 no reader found (set in all), bit 4 no reader found (0 in all) | EfxElement_InitializeCommonState.c:116; EfxElement_UpdateSpriteCurvesAndTransform.c:46, :55; EfxElement_DrawSpriteResource.c:67 |
| 0x4a | 1 | bits | flags 2 | bits 0-1 (point-table nodes): nonzero = identity emission matrix instead of transforming the sampled point, and the copy of that point has length 0 (MI_CpuCopy8.s:7-11 returns at once), so the emission position is not set from it (EfxNode_EvaluatePointTableEmission.c:125-127); bits 2-4: sprite camera-axes flag (one bit used), mesh transform mode | EfxElement_DrawSpriteResource.c:70; EfxElement_UpdateMeshCurvesAndTransform.c:47, :51 |
| 0x4b | 1 | bits | flags 3 | bit 1 mesh: skip the scale (also set in 3 kind-2 and 1 kind-0xd5 records, no reader there); bit 3 create a transform keyed to the element | EfxElement_UpdateMeshCurvesAndTransform.c:61; EfxElement_InitializeCommonState.c:36 |
| 0x4c | 1 | | no reader found | 8 in all | |
| 0x4d | 1 | u8 | draw skip period | non-zero N: a draw counter counts to N and flips a bit; the draw on which the bit turns on is skipped (one draw in 2N) | EfxElement_DrawByKind.c:5-10 |
| 0x4e | 1 | u8 | kind 2 only: position curve flag | 1 = relocate and use the vector at 0x13c; 1 in all 3279 | EfxElementResource_RelocateSpriteCurves.c:20-23; EfxElement_UpdateSpriteCurvesAndTransform.c:20 |
| 0x4f | 1 | | no reader found | 0 in all | |

Per kind (curve groups after the common part; "no reader found" bytes not
listed are 0 in all unless stated):

| kind | handler | record (end) | groups and fields | ROM |
|---|---|---|---|---|
| 0 | motion only | 0x50 (0x50) | common part; activation slots run on its updates (EfxElement_UpdateCommonState.c:91-94) | 370 |
| 2 | sprite | 0x180 (0x174) | EfxElement_UpdateSpriteCurvesAndTransform.c: 0x50 colour (:31), 0x94 rotation vec (:45), 0xc8 scale vec (:54), 0xfc depth bias lin (:28), 0x13c position vec when 0x4e = 1 (:24); 0x11c lin: relocated, no reader found, counts 0 in all; 0x12c u16 flags (below); 0x12e u16 no reader found; 0x130 sprite number, 0x131 sprite sequence number (key (0, 0x50 / 0x51, n), pointers written to 0x134 / 0x138, EfxElementResource_RelocateSpriteCurves.c:18-19); 0x132 u16 colour start offset range (EfxElement_InitializeSprite.c:115); 0x170 bit 0 fixed depth (EfxElement_DrawSpriteResource.c:91); 0x171 no reader found, varies | 3279 |
| 5 | mesh | 0x560 (0x560) | EfxElement_UpdateMeshCurvesAndTransform.c: 0x50 colour (:33), 0x94 rotation (:24), 0xc8 scale (:27), 0xfc position (:30), 0x140 depth bias lin (:32); 0x130 mesh selector chan, morph index and weight (EfxElement_DrawMeshComponents.c:150-175); components at 0x150, 0x228, 0x300, 0x3d8 (below); 0x4b0 u8[32] mesh numbers, pointers written to 0x4e0 (EfxElementResource_RelocateAndResolveReferences.c:34-43); byte 0x4b1+n also "interpolate attributes" for morph target n (EfxElement_DrawMeshComponents.c:162); 0x4d0 flags (EfxElement_DrawMeshComponents.c:69-74; bit 4 random mesh, EfxElement_InitializeMesh.c:41); 0x4d1 random mesh bound (EfxElement_InitializeMesh.c:42-45); 0x4d3 bits 0-1 (EfxElement_DrawMeshComponents.c:79-80) | 68 |
| 0xa2 | orthographic components | 0x3b0 (0x3b0) | EfxElement_DrawOrthographicComponents.c: 0x50 colour (:107); per component i = 0, 1: 0x94 + 0x34i vec (:251), 0xfc + 0x10i chan (:277), 0x11c + 0x34i vec (:282), 0x184 + 0x34i vec (:345), component 0x1ec + 0xd8i (:153, :169, :331); 0x3ac projection layer (:106); 0x39c-0x3ab no reader found, the same non-zero bytes in all; 0x3ad-0x3af no reader found, vary | 243 |
| 0xd | OAM sprites | 0x160 (0x15c) | EfxElement_UpdateOamSpriteCurves.c: 0x50 colour (:70), 0x94 position (:32), 0xc8 rotation (:41), 0xfc scale (:46), 0x130 and 0x140 blend coefficients lin, clamped 0-16 (:52-66); 0x150 colour transfer number, 0x151 OAM sprite number (pointers 0x154/0x158, EfxElementResource_RelocateOamSpriteChannels.c:19-20); 0x152 frame number, 1-based (EfxElement_InitializeOamSprites.c:21-24); 0x153 no reader found, varies | 247 |
| 0xe | BG3 | 0x160 (0x158) | EfxElement_EvaluateBg3Curves.c: 0x50 colour (:55), 0x94, 0xc8, 0xfc vec (:23-35), 0x130 and 0x140 blend coefficients lin (:38-45); 0x150 BG3 number (pointer written to 0x154, EfxElementResource_RelocateBg3Curves.c:19; EfxElement_ApplyBg3BlendAndQueueAffine.c:37); 0x151-0x153 no reader found, vary | 293 |
| 0xd2 | HBlank wave | (0x90) | 0x50, 0x60, 0x70 chan (EfxElementResource_RelocateHBlankWaveCurves.c); u32 enables 0x80 3D H offset, 0x84 0x4000014, 0x88 0x4000018, 0x8c 0x4000038 (GraphicsHBlankEffects.c:57-60) | not in the ROM |
| 0xd4 | actor palette | 0x100 (0x100) | BattleEffectActorPaletteRuntime.c: 0x50 rotation vec (:335), 0x84 scale vec (:339), 0xb8 colour (:318); 0xfc actor selection (:87); 0xfd colour application mode (:56, :311); 0xfe bit 0 restore on release (:607), bit 1 updates off (:214, :221) | 1044 |
| 0xd5 | scene colour | 0x110 (0x104) | EfxElementSceneColor.c: 0x50 colour (:206); 0x94 layer offset vec (:258), 0xc8 roll vec (:272); 0xfc colour layer mask (:229-235); 0xfd mode (:228, :241); 0xfe restore (:77); 0xff bit 0 colour off (:87), bit 1 transform off (:255); 0x102 map layer 1 offset and roll (:280-285), 0x100 battle draw view offset and roll (:286-291), 0x101 Scene3D projection offsets and roll (:292-300) enables | 1112 |
| 0xd6 | fog | (0xa8) | 0x50 colour, 0x94 chan (EfxElementResource_RelocateFogCurves.c); 0xa4 target flags: bit 0 map layer 0, bit 1 layer 2, bit 2 layer 1, bit 3 actors (FogEffect.c:91-107) | not in the ROM |
| 0xf | ribbon | 0x2c0 (0x2bc) | EfxElement_UpdatePositionHistoryAndChannels.c: 0x50 position vec (:21), 0xc8 depth lin (:54), 0xd8, 0xe8, 0xf8 lin (:57); EfxElement_DrawRibbonSegments.c: 0x84 colour (:95), components 0x108, 0x1e0 (:113), 0x2b8 u8 point count (:91; EfxElement_UpdatePositionHistoryAndChannels.c:52), 0x2b9 u8 position-history stride (EfxElement_UpdatePositionHistoryAndChannels.c:44-49), 0x2ba bit 0 fixed Z (EfxElement_DrawRibbonSegments.c:142), bit 1 polygon id per segment (:114), bit 2 scale the U step (:189) | 46 |
| 0x10 | dual-screen 3D | 0x1b0 (0x1a8) | EfxElement_UpdateDualScreen3DState.c:39 (0x50 colour), :33, :36 (0x94 and 0xc8 vec), :45-47 (0xfc, 0x140, 0x150 lin), :24 (0x10c position vec), :49 (0x160 clear colour); 0x1a4 bit 0 draw as a transformed quad instead (EfxElement_UpdateDualScreen3DState.c:48; EfxElement_DrawTransformed3DQuad.c:25); 0x1a5 no reader found, varies | 14 |

Kind 2 flags at 0x12c (u16): bit 2 release when the frame runs out; bit 3
loop (wrap the frame index); bit 5 rotation follows the motion direction
instead of the rotation curve; bits 6-7 / 8-9 X / Y flip at creation (1
random, 2 alternate); bit 10 random start; bit 11 frame from the tick
(sequence progress advances with the tick); bit 12 start from the emission
index; bit 13 to the frame drawer; bit 14 random colour start; bits 0-1,
4, 15 no reader found, bits 0-1 set in all 3279 (EfxElement_InitializeSprite.c:59-124;
EfxElement_UpdateSprite.c:7; EfxElement_DrawSpriteResource.c:46, :80,
:93-98; EfxElement_UpdateSpriteCurvesAndTransform.c:43).

Component block (0xd8 bytes; elements 5, 0xa2, 0xf;
EfxElementResource_RelocateComponentBlock.c:11-19,
EfxElementResource_ResolveComponentReferences.c):

| offset | size | type | field | meaning | reader |
|---|---|---|---|---|---|
| 0x00, 0x10 | 16 each | chan | texture U, V parameter | relocated as one vector group; ortho reads it as a vector | EfxElement_DrawMeshComponents.c:135-136; EfxElement_DrawOrthographicComponents.c:403 |
| 0x20 | 16 | chan | third descriptor of that group | no reader found except as the ortho vector's z | |
| 0x30 | 4 | | vector group modes | read by the ortho vector only | EfxElement_DrawOrthographicComponents.c:403 |
| 0x34 | 0x44 | colour | component colour | | EfxElement_DrawMeshComponents.c:132; EfxElement_DrawRibbonSegments.c:94 |
| 0x78 | 16 | chan | component value | mesh: per-component draw word; ribbon: texture U step | EfxElement_DrawMeshComponents.c:139; EfxElement_DrawRibbonSegments.c:167 |
| 0x88 | 1 | u8 | component kind | 0 none, 1 mesh, 2 texture, 3 sprite, 4, 5 | EfxElementResource_ResolveComponentReferences.c:8-41; EfxElement_DrawMeshComponents.c:86-121 |
| 0x89 | 1 | u8 | mesh number | kind 1 | EfxElementResource_ResolveComponentReferences.c:12-14 |
| 0x8a | 1 | u8 | texture number | kind 2 | :24-26 |
| 0x8b | 1 | u8 | second texture | bit 7: key kind 0x53 with bits 0-6, else 0x52 | :27-33 |
| 0x8c | 1 | | no reader found | | |
| 0x8d, 0x8e | 1 each | u8 | sprite, sprite sequence number | kind 3 | :37-43 |
| 0x8f | 1 | u8 | mesh draw byte | | EfxElement_DrawMeshComponents.c:90 |
| 0x90 | 1 | | no reader found | | |
| 0x91 | 1 | s8 | vertex colour mode | cleared at relocation when 0x92 bits 4-5 are 0 | EfxElement_DrawMeshComponents.c:128; EfxElementResource_RelocateComponentBlock.c:15-17 |
| 0x92 | 2 | bits | component flags | bits 0-2 draw control code (mesh only; bits 0-1 are also set in ortho and ribbon components, no reader there), 3 swap UV pairs, 4-5, 6 loop the sprite, 7 constant colour, 8 | EfxElement_DrawMeshComponents.c:89, :126-131; EfxElementResource_GetComponentTextureData.c:54 |
| 0x94 | 4 | s32 | mesh draw word | | EfxElement_DrawMeshComponents.c:129 |
| 0x98 | 0x14 | ptr[5] | mesh, texture, second texture, sprite, sequence | written at relocation | EfxElementResource_ResolveComponentReferences.c:11-38 |
| 0xac, 0xb0 | 4 each | s32 | random U, V offset bounds | | EfxElement_InitializeMesh.c:22-33; EfxElement_InitializeRibbonSegments.c:30-33 |
| 0xb4 | 4 | u32 | texture repeat selector | 0, 1, 4, 5 map to GX repeat modes | Efx_DrawTexturedMeshResource.c:122; EfxElement_DrawOrthographicComponents.c:180; EfxElement_DrawRibbonSegments.c:157-159 |
| 0xb8 | 16 | | no reader found | the same 8 non-zero bytes in all | |
| 0xc8 | 16 | lin | relocated | no reader found | |

ROM component kinds: 0 x425, 2 x313, 5 x112 (1, 3, 4 never).

### Transform record (0x700)

Read through the transform instance (+0xe0, EfxTransform_Create.c:35).

| offset | size | type | field | meaning | reader |
|---|---|---|---|---|---|
| 0x00 | 0x34 | vec | position | tracked for direction when 0x9f is non-zero | EfxTransform_UpdateCurves.c:17-34 |
| 0x34 | 0x34 | vec | rotation | | EfxTransform_UpdateCurves.c:36 |
| 0x68 | 0x34 | vec | scale | | EfxTransform_UpdateCurves.c:38 |
| 0x9c | 2 | u16 | id | matched by EfxTransform_Find | EfxTransformResource_Bind.c:10; EfxTransform_Find.c:10 |
| 0x9e | 1 | u8 | kind (path) | | EfxTransformResource_Relocate.c:5; EfxTransform_Create.c:13; EfxTransform_Update.c:5 |
| 0x9f | 1 | u8 | orientation mode | 1 face the motion, 2 / 3 first / second attachment matrix | EfxTransform_BuildMatrices.c:19-41; EfxTransform_UpdateCurves.c:17 |
| 0xa0 | 1 | u8 | rotation order | | EfxTransform_BuildMatrices.c:17 |
| 0xa1 | 1 | u8 | position mode | 0 add the path position | EfxTransform_BuildMatrices.c:18 |
| 0xa2 | 2 | u16 | tick offset | subtracted from the tick | EfxTransform_UpdateCurves.c:12 |
| 0xa4 | 2 | u16 | tick limit | non-zero: the curve update returns 0 past it | EfxTransform_UpdateCurves.c:14-15 |
| 0xa6 | 1 | | no reader found | | |
| 0xa7 | 1 | u8 | mirror | 1 = scale X by -1 for attachment kind 1 | Curve_EvaluateAttachedMatrix.c:187, :194 |
| 0xa8 | 1 | | no reader found | | |
| 0xa9-0xab | 3 | s8[3] | X rotation, degrees | per instance facing case | Curve_EvaluateAttachedMatrix.c:191, :198, :201, :205 |

Attachment descriptor (0x84 bytes, Curve_RelocateAttachedPosition.c): a
vector group (offset, Curve_EvaluateAttachedPositionCore.c:62), then 0x3c
attachment kind (map anchor, unit, tile, screen and dual-screen cases,
:63-297), 0x3d subselector (:146, :184), 0x3e bit 0 refresh the unit
attachment every tick (:176). 0x34-0x3b and 0x3f-0x83: no reader found;
+0x34, +0x36, +0x3f and +0x40 vary in the ROM.

Control-point group (0x80 bytes,
EfxTransformResource_RelocateControlPointCurves.c): chan 0x00 position
along start-to-end, 0x10 radius, 0x20 angle
(EfxTransform_EvaluatePathControlPoint.c:28-34); 0x31 bit 1 use the angle
at tick 0 (EfxTransform_InitThreePointPath.c:9-10,
EfxTransform_UpdateThreePointPath.c:24); the rest no reader found.

| kind | path | record (end) | groups | ROM |
|---|---|---|---|---|
| 0 | attached | 0x130 (0x130) | 0xac attachment (EfxTransform_UpdateAttachedPath.c:10) | 922 |
| 1 | linear | 0x1d0 (0x1c4) | 0xac weight chan, 0xbc start, 0x140 end (EfxTransform_UpdateLinearPath.c:16-20) | 31 |
| 2 | three-point | 0x250 (0x244) | 0xac start, 0x130 end, 0x1b4 control point, 0x234 path parameter chan (EfxTransform_UpdateThreePointPath.c:20-35) | 37 |
| 3 | four-point | (0x2d0) | 0xac, 0x130 attachments, 0x1b4, 0x234 control points, 0x2b4 chan (EfxTransformResource_RelocateFourPointPath.c; EfxTransform_UpdateFourPointPath.c:24-47) | not in the ROM |

## Sequence chunks (0x600, 0x610, 0x620)

0x600, sequence descriptor (all 949 are 0xb0 bytes):

| body offset | size | field | evidence |
|---|---|---|---|
| 0 | 1 | not read; 0 | |
| 1 | 1 | sequence index | EfxSequenceResource_CopyHeader.c:7; EfxSequenceResource_BindDescriptor.c:5 |
| 2 | 2 | not read; 0 | |
| 4 | 0x2c | descriptor, copied or bound in place (below) | EfxSequenceResource_CopyHeader.c:8; EfxSequenceResource_BindDescriptor.c:6-15 |
| 0x30 | 0x40 | 16 command-pointer slots, zeroed when bound in place (0 in the ROM) | EfxSequenceResource_BindDescriptor.c:9-14 |
| 0x70 | .. | not read (both paths return body + 0x70); 0 in the ROM | EfxSequenceResource_CopyHeader.c:10; EfxSequenceResource_BindDescriptor.c:18 |

The sequence descriptor starts at body + 4
(include/efx_sequence_resource.h:48-72). A command index
names one of the sequence's 16 command slots (descriptor + 0x2c); 0 =
none. "Tick" is the sequence's whole tick counter
(EfxSequence_Update.c:41-42); a command with tick t starts when the counter
passes t, and at restart when t is 0 (EfxSequence_Restart.c:31-44).

| descriptor offset | size | type | field | meaning | reader |
|---|---|---|---|---|---|
| 0 | 1 | u8 | sequence index | the bound path writes body byte 1 here; equal to it in all 949 | EfxSequenceResource_BindDescriptor.c:8; EfxSequenceResource_ResetDescriptor.c:13 |
| 1 | 1 | u8 | initial command | started at the tick at +0x18 | EfxSequence_Update.c:90-98; EfxSequence_Restart.c:31-32 |
| 2 | 6 | u8[6] | timed commands | each started at its tick at +0x1a; the first also records its serial | EfxSequence_Update.c:104-112; EfxSequence_Restart.c:37-44 |
| 8 | 1 | u8 | completion command | started once when no command and no node is left | EfxSequence_Update.c:133-146 |
| 9 | 1 | u8 | attachment command | started once per attachment, from the tick at +0x26 every interval; an attachment whose signal-mask bit is set gets the signal callback instead | EfxSequence_Update.c:150-193; EfxSequence_Init.c:20-21 |
| 0x0a | 11 | u8[11] | selector commands | command for sequence selector i (Efx_StartInstanceSequence); the highest non-zero i is stored at +0x16 bits 4-7 | EfxHandleSequencePresentationRuntime.c:109-114; EfxSequenceResource_UpdateLastSelector.c:8-16 |
| 0x15 | 1 | u8 | completion gate | non-zero: when nothing is waiting and every attachment has started, go on to the completion check | EfxSequence_Update.c:129-131 |
| 0x16 | 1 | bits | flags | bit 0 play the attachment command; bit 1 interval = +0x2a - +0x26, else +0x26 - timed tick 0; bits 4-7 the last selector, written at load (0 in the file; when 15, bit 1 is cleared first); bits 2-3 no reader found | EfxSequence_Init.c:20-28; EfxSequenceResource_UpdateLastSelector.c:7-16; EfxInstanceResourceRuntime.c:228; EfxPoolResourcePlaybackRuntime.c:988; EfxMap_ImportLoadedResource.c:40-41 |
| 0x17 | 1 | | no reader found | 0 in all | |
| 0x18 | 2 | s16 | initial command tick | | EfxSequence_Update.c:90-91; EfxSequence_Restart.c:31 |
| 0x1a | 12 | s16[6] | timed command ticks | | EfxSequence_Update.c:106-107; EfxSequence_Restart.c:41 |
| 0x26 | 2 | s16 | first attachment tick | timed event 26 moves it | EfxSequence_Update.c:159-160; EfxSequence_Init.c:23-26; EfxTimedEvents.c:519-525 |
| 0x28 | 2 | | no reader found | cleared by EfxSequenceResource_InitDescriptor (copy path, before the copy); non-zero in 5 descriptors | EfxSequenceResource_InitDescriptor.c:16 |
| 0x2a | 2 | s16 | attachment interval end tick | with +0x16 bit 1; timed event 26 moves it | EfxSequence_Init.c:23-24; EfxTimedEvents.c:525 |

ROM (`check`): every non-zero command index (initial 163, timed 1086,
attachment 466, selector 521) names a 0x610 command of the same sequence
in the same file, and every tick is non-negative; selector 0 is unused in
all; +0x16 is 2 or 3 in all, so bits 4-7 are always recomputed. `check`
fails on an index of 16 or more, one with no command in the file, a
sequence index of 128 or more, or descriptor byte 0 differing from body
byte 1.

0x610, sequence command:

| body offset | size | field | evidence |
|---|---|---|---|
| 0 | 1 | sequence index | EfxSequenceResource_CopyCommandHeader.c:7; EfxSequenceResource_BindCommandDescriptor.c:9 |
| 1 | 1 | command index | same |
| 2 | 2 | not read; 0 | |
| 4 | 4 | command header, copied; byte 0 no reader found (0 in all); byte 1 transform setup mode: 1 = create the listed transforms when playback starts, 0 = create each node's transform tree (1 in all 2365); byte 2 = transform id count (the aux bytes); byte 3 = entry limit, entries 1 to limit - 1 are played (0 = 16) | EfxSequenceResource_CopyCommandHeader.c:9-11; EfxSequenceResource_BindCommandDescriptor.c:10-12; EfxCommand_StartPlayback.c:27-41, :75-77; EfxCommand_AdvancePlayback.c:20-24 |
| 8 | aux | transform resource ids (u8 each; 1387 defined in the same file, 7 not) | EfxSequenceResource_CopyCommandHeader.c:10-11; EfxCommand_StartPlayback.c:32-33 |
| 8 + aux | .. | not read (8-12 bytes in the ROM) | |

0x620, sequence command entry:

| body offset | size | field | evidence |
|---|---|---|---|
| 0 | 4 | sequence, command, entry index, signed byte (arguments of the allocation) | EfxSequenceResource_CopyCommandEntry.c:8-9; EfxSequenceResource_BindCommandEntry.c:8-10 |
| 4 | 12 | not read (the bound path overwrites them with the entry); 0 in all | EfxSequenceResource_BindCommandEntry.c:12-13 |
| 16 | .. | the entry (below) | EfxSequenceResource_CopyCommandEntry.c:11-12; EfxSequenceResource_BindCommandEntry.c:12-14 |

Body bytes 0 and 1 choose the 0x610 command (128 sequences, 16 commands);
byte 2 is the entry's slot in the command's 16-entry table
(EfxSequenceResource_BindCommandEntry.c:14; EfxCommandResource_AllocateEntry.c:11-29,
0 = first free slot) and byte 3 its kind, written by Allocate
(EfxCommandResource_AllocateEntry.c:27) and then overwritten by the copy
(EfxSequenceResource_CopyCommandEntry.c:11). In all 9316 ROM entries bytes
2 and 3 equal entry bytes 0 and 1, the slot is 1 or more and below the
command's entry limit (playback starts at slot 1,
EfxCommand_StartPlayback.c:40, EfxCommand_AdvancePlayback.c:24), and the
command and its 0x600 sequence are in the same file (`check` fails
otherwise).

The entry is not relocated: `EfxCommand_GetEntryBodyByKind` (called by
both paths, EfxSequenceResource_CopyCommandEntry.c:12,
EfxSequenceResource_BindCommandEntry.c:15-16) switches on entry byte 1
(EfxCommand_GetEntryBodyByKind.c:5-12). The getters return 32-bit addresses.
Kinds 0 and 1 use fixed offsets (EfxCommand_GetEntryBody.c:5,
EfxCommand_GetKindOneEntryBody.c:5-6). Kind 2 uses the event slot count at
entry byte 0x11 (EfxCommand_GetTimedEventEntryBody.c:9-10). Both callers
discard the result.

Entry, common part (readers: EfxCommand_StartPlayback.c view :2-13,
EfxCommand_AdvancePlayback.c view :2-11, EfxCommand_ActivateScheduledNode.c
view :3-14, EfxSequence_Update.c view :34-38; found by a grep for the
command's entry table, `commandEntr` and `entries[`, over src/main):

| entry offset | size | type | field | meaning | reader |
|---|---|---|---|---|---|
| 0 | 1 | u8 | entry index | the node's command-entry id and key bits 8-15; the slot freed on reset | EfxCommand_StartPlayback.c:79-91; EfxCommand_ActivateScheduledNode.c:10-25; EfxSequence_Update.c:62-64; EfxCommandResource_Reset.c:13 |
| 1 | 1 | u8 | kind | 1 node activation, 2 timed events; 0 is dispatched like 1 but never played; others are ignored | EfxCommand_StartPlayback.c:46, :71; EfxCommand_AdvancePlayback.c:30, :54; EfxCommand_ExecuteScheduledEntry.c:6-20 |
| 2 | 1 | u8 | node lifetime mode | 0 = the node lives end - start ticks, else unlimited | EfxCommand_StartPlayback.c:85-91; EfxCommand_ActivateScheduledNode.c:17-25 |
| 3 | 2 | | no reader found | 0 in all | |
| 5 | 1 | bits | flags | bit 0 enabled; bits 1-2 = 1: kind 1 plays only when the instance's signal mask has the attachment's bit; bits 3-7 no reader found | EfxCommand_StartPlayback.c:46, :67-70; EfxCommand_AdvancePlayback.c:29, :49-53 |
| 6 | 2 | | no reader found | 0 in all | |
| 8 | 4 | s32 | start tick | kind 1: activation tick (0 = at start); kind 2: first tick | EfxCommand_StartPlayback.c:78; EfxCommand_AdvancePlayback.c:32, :50, :55; EfxCommand_ActivateScheduledNode.c:9 |
| 12 | 4 | s32 | end tick | kind 1: lifetime end (mode 0); kind 2: events run while the tick is at most end + 1 | EfxCommand_StartPlayback.c:87; EfxCommand_AdvancePlayback.c:31; EfxCommand_ActivateScheduledNode.c:19 |

Kind 1, node activation (0x24 bytes in all 7489): `EfxNode_ActivateFromResources`
with these ids (EfxCommand_StartPlayback.c:72-92,
EfxCommand_ActivateScheduledNode.c:8-26):

| entry offset | size | type | field | meaning | reader |
|---|---|---|---|---|---|
| 0x10 | 2 | u16 | node id | 0 = none; node table slot | EfxCommand_StartPlayback.c:72-73; EfxCommand_ActivateScheduledNode.c:8 |
| 0x12 | 2 | u16 | element id | 0 = no activation | EfxCommand_StartPlayback.c:86; EfxNode_ActivateFromResources.c:22 |
| 0x14 | 1 | bits | flags 2 | bit 0: key the node and its transforms by entry index (also when they are released at the end) | EfxCommand_StartPlayback.c:75-83; EfxCommand_ActivateScheduledNode.c:10-16; EfxSequence_Update.c:60-66 |
| 0x15 | 15 | | no reader found | 0 in all | |

ROM: node id 0 in 184 entries, element id 0 in 202; every other id names a
node or element in the same file (`check` fails otherwise).

EfxTimedEvents.c:121-542 executes kind 2 commands using the timed-event
record in include/efx_timed_event.h:15-36.

| entry offset | size | type | field | meaning | reader |
|---|---|---|---|---|---|
| 0x10 | 1 | u8 | event count | | EfxTimedEvents.c:153, :540 |
| 0x11 | 1 | u8 | event slots | records stored; count <= slots in all; used only to compute the address the caller discards | include/efx_timed_event.h:7-12; EfxCommand_GetTimedEventEntryBody.c:9-10 |
| 0x12 | 2 | | no reader found | 0 in all | |
| 0x14 | 0x34 * slots | | event records | slots past the count: no reader (6 of 3113 hold stale bytes) | EfxTimedEvents.c:158 |
| .. | 4 | | no reader found | the last 4 bytes of every entry | |

An event runs when its trigger tick is the current tick or the one before;
the loop stops at the first later event (EfxTimedEvents.c:159-160), so
trigger ticks must not decrease: they do not in any ROM entry (`check`
fails otherwise). Event record (0x34 bytes):

| offset | size | type | field | meaning | reader |
|---|---|---|---|---|---|
| 0 | 1 | u8 | opcode | below; unlisted opcodes do nothing | EfxTimedEvents.c:164 |
| 1 | 1 | | no reader found | 0 in all | |
| 2 | 2 | u16 | trigger tick | | EfxTimedEvents.c:159-160 |
| 4 | 4 | u32 | argument | per opcode | |
| 8 | 4 | u32 | argument 2 | per opcode | |
| 0x12 | 0x18 | char | sound archive name | opcode 5: matched against the common, menu, event and summon archive tags, else loaded by path | EfxAudio_PlaySoundEvent.c:22-41; EfxPoolResourcePlaybackRuntime.c:768-774 |
| 0x2a | 1 | u8 | sound sequence number | opcode 5: 1-based, 0 = no sound | EfxAudio_PlaySoundEvent.c:19; EfxPoolResourcePlaybackRuntime.c:768 |
| 0x2c | 4 | `SndPlayer *` | sound player slot | The ROM stores zero. Retain writes the runtime player pointer. | EfxPoolResourcePlaybackRuntime.c:768, :774; EfxAudio_PlaySoundEvent.c:16-19 |
| 0x30 | 1 | u8 | flags | 1 = only for the last attachment; opcode 5: bits 1-7 volume cut in percent (plays at 100 - v) | EfxTimedEvents.c:161-163; include/efx_timed_event.h:26-32; EfxAudio_PlaySoundEvent.c:18 |

Other bytes: no reader found. Opcodes (EfxTimedEvents.c:164-535; ROM counts
from `check`):

| opcode | action | arguments | reader | ROM |
|---|---|---|---|---|
| 3 | signal the current attachment target (callback with its battle slot) | | EfxTimedEvents.c:169 | 580 |
| 4 | signal the primary target | | EfxTimedEvents.c:211 | 27 |
| 5, 0x27 | play a sound | 0x12-0x30 | EfxTimedEvents.c:235-237 | 1965, 0 |
| 6 | release the sound archives of all opcode-5 events in the group | | EfxTimedEvents.c:239-285 | 10 |
| 8 | release the other commands and transforms | | EfxTimedEvents.c:288-291 | 747 |
| 10, 11 | resume, pause map texture animation | | EfxTimedEvents.c:293-298 | 0 |
| 13 | start effect instance +4 with sequence +8 | +4, +8 | EfxTimedEvents.c:299-303 | 0 |
| 21 | fade actors and map layers to white over +4 ticks (0 = restore) | +4 | EfxTimedEvents.c:308-434 | 516 |
| 22 | scene runtime state 1 -> 2 | | EfxTimedEvents.c:304-307 | 2 |
| 26 | move the attachment trigger ticks so the last one is at +4 | +4 | EfxTimedEvents.c:515-529 | 42 |
| 28, 29 | fade to white, black over (u16) +4 | +4 | EfxTimedEvents.c:530-535 | 13, 0 |
| 0x29 | release the other commands, fading them out over +4 ticks (below 2: at once) | +4 | EfxTimedEvents.c:435-437; EfxSequence_RequestReleaseOtherCommands.c:15-24 | 48 |
| 0x2a | release nodes and transforms except the current | | EfxTimedEvents.c:165-168 | 200 |
| 0x2b | camera move over +4 steps (0 = 1), focus +8 byte: 1 attachment unit, 2 indexed attachment, 4 centre of all attachments, 5 instance focus tile, 6 attachment effect position, 3 uninitialised focus | +4, +8 (byte) | EfxTimedEvents.c:438-514 | 586 |

ROM bytes with no reader that vary: opcode 22 byte 4 and opcode 0x2b byte
10 (unproven: they may be editor data).

The copy path copies `length - 24` bytes from body + 16
(EfxSequenceResource_CopyCommandEntry.c:11 with `chunkBytes - 8`,
Efx_ParseResourceCommand.c:39), which runs 4 bytes past the chunk; the
bound path copies `length - 28` (EfxSequenceResource_BindCommandEntry.c:13,
Efx_ParseResource.c:230). For the last chunk of one ROM file the copy
path's extra 4 bytes lie past the end of the file.

## Resource payload chunk (0xb00)

| body offset | size | field | evidence |
|---|---|---|---|
| 0 | 2 | resource key id | Efx_ReadOrCreateResourcePayload.c:12 |
| 2 | 1 | kind (below) | :50 |
| 3 | 1 | resource number | :44 (the key is compared whole by `Efx_FindResourceNodeByKey`, :46) |
| 4 | .. | payload, by kind; an existing node with the same key is refilled | :46-93; Efx_ReadResourcePayloadByKind.c:5-28 |

Kinds: 0x50 sprite, 0x51 sprite sequence, 0x52 texture, 0x54 mesh, 0x5b
colour transfer, 0x5c OAM sprite, 0x5d BG3; 0x53, 0x55, 0x57, 0x5a are
accepted with no payload reader; others return 0 (:50-93). ROM counts:
sprite 1851, sprite sequence 742, texture 2020, mesh 60, colour transfer
174, OAM sprite 174, BG3 192. Every payload ends inside its chunk; the
remaining 0-15 bytes up to the 16-byte chunk end are not read and hold
stale non-zero bytes in most chunks (`check`: alignment pad 3558 zero
bytes, 23196 stale).

### 0x52 texture (Efx_ReadTextureResourcePayload.c)

| offset | size | field | evidence |
|---|---|---|---|
| 0 | 1 | format code; 0xff = no texture (1 byte payload) | :34-37 |
| 1 | 1 | not read | |
| 2 | 1 | palette code | :38 |
| 3 | 1 | not read | |
| 4 | 2 | width | :39 |
| 6 | 2 | height | :40 |
| 8 | 4 | two u16 stored at +0xa8/+0xaa of the node; no reader found | :41-42 |
| 12 | 4 | not read | :43 (cursor = payload + 16) |
| 16 | .. | palette, if the code is not 0: code << 6 bytes (formats 0, 0x80), << 10 (1, 0x81), code * 2 (6, 7, 8) | :46-60 |
| .. | .. | texels: width*height/2 (format 0), *1 (1, 6, 7), /4 (8), *2 (2), *3 (3), *4 (4, 0x80, 0x81) | :62-82 |

GX format: code 6 -> 6 (A5I3), 7 -> 1 (A3I5), 8 -> 5 (4x4 compressed), any
other -> 0 (:83-88). The upload sends `palette code * 2` palette bytes
(EfxTextureResourceHeapId.c:111) and `width * height` texel bytes
except for format 8 (:122-123). ROM: 1534 format-6 textures with 8
colours (16 bytes) and 486 format-7 with 32 colours (64 bytes); sizes 16x16
to 128x256, most 32x32 and 64x64. The texel bit split of A3I5/A5I3 is DS
hardware behaviour (GBATEK), as in sprites.md.

### 0x50 sprite (Efx_ReadSpriteResourcePayload.c)

| offset | size | field | evidence |
|---|---|---|---|
| 0 | 2 | frame record count | :13 |
| 2 | 1 | texture count | :14 |
| 3 | 1 | stored at +0x1f of the node, cleared on release; no reader found; 0 in all | :15; Efx_ReleaseSpriteResourcePayload.c:13 |
| 4 | 4 | logical frame count (bounds the frame index) | :16; Efx_GetSpriteFrameByIndex.c:10, :13 |
| 8 | 0x70 * count | frame records (copied into 0x80-byte slots) | :18-32 |
| .. | texture count | texture numbers; texture i = the 0x52 node with key (0, 0x52, number) | :33-43 |

Frame record (readers: Efx_DrawSpriteResourceFrame.c, EfxAux_DrawSpriteFrame.c,
ov000/EfxElementResource_GetComponentTextureData.c, through
`Efx_GetSpriteFrameByIndex`):

| offset | size | field | evidence |
|---|---|---|---|
| 0x00, 0x10, 0x20, 0x30 | 12 each | quad vertex i: s32 x, y, z | Efx_DrawSpriteResourceFrame.c:97-100; ov000/Vec3_AddXYKeepFirstZ.c:6-8; EfxAux_DrawSpriteFrame.c:76-78 |
| 0x0c, 0x1c, 0x2c, 0x3c | 4 each | no reader found | |
| 0x40 | 32 | per vertex s32 u, v (fx12 of the texture size: `<< widthShift`) | Efx_DrawSpriteResourceFrame.c:192-200, :289-302; EfxAux_DrawSpriteFrame.c:82 |
| 0x60 | 4 | RGBA modulation; alpha <= 1 skips the frame | Efx_DrawSpriteResourceFrame.c:110-111 |
| 0x64 | 8 | two words passed to the mesh draw-control state | EfxElement_DrawMeshComponents.c:117-120; Efx_DrawTexturedMeshResource.c:115 |
| 0x6c | 1 | flags: bit 0 starts a logical frame, bit 1 ends a multi-record frame | Efx_GetSpriteFrameByIndex.c:24-27; Efx_DrawSpriteResourceFrame.c:74-79, :309-311 |
| 0x6d | 1 | texture index into the sprite's texture list | Efx_GetSpriteFrameTextureInfo.c:7 |
| 0x6e | 2 | no reader found | |

ROM: 1851 sprites, each with one texture, whose number always names a
texture chunk in the same file; the logical frame count equals the
number of records with flag bit 0 in every sprite; every texture index is
below the texture count.

### 0x51 sprite sequence (Efx_ReadSpriteSequenceResourcePayload.c)

u16 entry count (:19), then 16-byte entries (:21-29):

| offset | size | field | evidence |
|---|---|---|---|
| 0 | s32 | X offset | EfxElement_DrawSpriteResource.c:108 |
| 4 | s32 | Y offset | EfxElement_DrawSpriteResource.c:109 |
| 8 | 1 | op: 0 show for `+9` ticks, 1 jump to entry `+0xc`, 2 end | Efx_GetSpriteSequenceEntryAtTime.c:22-38; Efx_GetSpriteSequenceEntryForPlaybackState.c |
| 9 | 1 | duration (op 0); summed into the totals at read time | Efx_ReadSpriteSequenceResourcePayload.c:35-38 |
| 10 | s16 | sprite frame index | EfxElement_DrawSpriteResource.c:107; ov000/EfxElementResource_GetComponentTextureData.c:56 |
| 12 | s16 | jump target (op 1) | Efx_GetSpriteSequenceEntryAtTime.c:29-30 |
| 14 | 2 | not read; 0 in all | |

ROM ops: 0 x1527, 1 x52.

### 0x5c OAM sprite (Efx_ReadOamSpriteResourcePayload.c)

u8 frame count (:42); per frame u8 part count (:53) and 20-byte parts
(:64-68); then u32 graphics byte count (:77) and the graphics, uploaded to
OBJ VRAM (:79-91). The part copy takes bytes 0-9, 11-13 and 15-17 into a
16-byte `OamSpritePart` (Efx_ReadOamSpriteResourcePayload.c:65-67,
oam_sprite.h:8-23). The effect and menu renderers share this runtime
layout.

| part byte | field | evidence |
|---|---|---|
| 0, 2 | s16 X, Y pixel offset | EfxElementOamSprites.c:116-117 |
| 4, 6, 7, 8 | affine enable, horizontal flip, vertical flip, double size or disable | EfxElementOamSprites.c:92 (`Oam_PackTransformFlags`) |
| 5, 9 | copied; no reader (`unk_05`, `unk_09`); 0 in all | |
| 10, 14, 18, 19 | not copied | Efx_ReadOamSpriteResourcePayload.c:65-67 |
| 11 | colour mode (attribute 0 bit 13) | EfxElementOamSprites.c:155, :159 |
| 12, 13 | shape, size codes | EfxElementOamSprites.c:91 |
| 15 | palette bank (attribute 2 bits 12-15) | EfxElementOamSprites.c:153, :165 |
| 16 | u16 attribute 2 base (tile number) | EfxElementOamSprites.c:154, :165 |

### 0x5d BG3 (Efx_ReadBg3ResourcePayload.c)

u32 width, u32 height, u16 screen format, u32 data byte count (:12-15);
format 8 adds a 0x200-byte palette before the data (:17-24). ROM: 192,
all 128x128, format 8, 16384 data bytes.

### 0x5b colour transfer (Color_ReadTransferResourcePayload.c)

u16, u8, u32 byte count, then that many bytes, copied (:21-26). The
function returns payload + 7 (:28), not the end of the data; the chunk
length still bounds it.

### 0x54 mesh (Efx_ReadMeshResourcePayload.c)

u8 flags (bits 0-2, :23-26), u8 not read, eight u16 counts: triangles,
quads, vertices, directions, colours, uv pairs, textures, 0x14-byte
records (:27-34); then vertices x16, directions x16, colours x4, uv pairs
x8, records x0x14 (:36-87), with flag bit 0 two index lists of
(3*triangles + 4*quads) u16 each (:88-104), one byte per primitive
(:105-112) and one texture number per texture (:113-130). ROM: 60, all
flags 7.

## Checks

`python3 tools/ffta2efx.py check` (exit 0), abridged:

    efx: 421 files, versions {10: 421}
      chunk (class, type): 0x600 949, 0x610 2365, 0x620 9316, 0x700 990, 0x800 7678, 0xa00 6716, 0xb00 5213
      resource kinds: sprite 1851, sprite sequence 742, texture 2020, mesh 60, colour transfer 174, oam sprite 174, bg3 192
      node kinds: 0x0 854, 0x1 5577, 0x2 139, 0x3 655, 0x4 11, 0x5 75, 0x7 367
        node record bytes: curve descriptors 4305388, fields 522104, no reader found 264212, past the relocator end 38024
      element kinds: 0x0 370, 0x2 3279, 0x5 68, 0xd 247, 0xe 293, 0xf 46, 0x10 14, 0xa2 243, 0xd4 1044, 0xd5 1112
        element record bytes: curve descriptors 1998269, fields 192017, no reader found 163330, past the relocator end 56320
      transform kinds: 0x0 922, 0x1 31, 0x2 37
        transform record bytes: curve descriptors 208292, fields 17071, no reader found 90397, past the relocator end 816
      curve tables checked (keys ascending, first key <= 0): 176724
      curve first key < 0: 17
      element component kind 0: 425, 2: 313, 5: 112
      node activation element id: in the file: 1238
      node activation node id: in the file: 1242
      node transform resource id: in the file: 4538, not in the file: 10
      element sprite / sprite sequence / mesh / oam sprite / colour transfer / bg3 / component texture: in the file (all)
      sprite element position curve flag (0x4e) = 1: 3279
      sprite texture id found in the file: 1851
      sequence entry kind 1: 7489, kind 2: 1827
      node activation entry node id in the file: 7305, 0: 184; element id in the file: 7287, 0: 202
      command transform setup mode 1: 2365; command transform id in the file: 1387, not in the file: 7
      command chunk bytes 32, bound slot 52: 1505, 68: 518, 84: 235, 100: 107
      sequence initial / timed / attachment / selector command in the file: 163 / 1086 / 466 / 521
      timed event opcodes: 3 x580, 4 x27, 5 x1965, 6 x10, 8 x747, 21 x516, 22 x2, 26 x42, 28 x13, 41 x48, 42 x200, 43 x586
      files with a loader path candidate: 420 of 421
    failures: 0

Every byte of every file is labelled (header, chunk header, record fields,
curve descriptors, curve tables, payload fields, "unread", "no reader
found", alignment padding); a gap, an overlap or a payload that runs past
its chunk is a failure. For node, element and transform chunks `check` also
fails on: a kind with no relocator; an offset word that is not the
relocator's end rounded up to 16; a curve table (count non-zero) outside the
pool, keys not strictly ascending or a first key above 0; a record id or
an id the record names (activation node and element
ids, the node's transform id) outside its table (128 / 128 / 32 slots); the
in-record id or kind differing from the chunk header. Whether a named id or
resource number is defined in the same file is a statistic, not a failure:
the common files are loaded into the same groups (Files and loaders), and
the 10 transform ids not in their file are such cases or unused (not
proven). For 0x600 descriptors and 0x610 commands it fails as stated
under Sequence chunks. For 0x620 entries `check` fails on: an entry kind other than 0-2;
header bytes 2-3 differing from entry bytes 0-1; a sequence or command
index outside 128 / 16, or no such 0x600 sequence or 0x610 command in the
file; an entry slot at or past the command's entry limit; a kind-1 node or
element id outside its table or (non-zero) not defined in the file; more
timed events than slots, slots past the chunk, or decreasing trigger
ticks. Unlike the record cross-references these are failures because every
ROM entry satisfies them; the 0x610 transform ids (7 not in their file)
stay a statistic. Tests: `tools/tests/test_ffta2efx.py` (synthetic files,
records and entries). `python3 tools/ffta2efx.py records ID [--curves]` lists one
file's records and sequence entries field by field (output under build/ if saved); `png` writes
the 2020 format-6/7 textures.

Method and limits for "no reader found". Every reader of a record is
reached from a resource-table lookup or a pointer copied from one. The
table users were enumerated by grep: node table
(EfxNode_ActivateFromResources.c:19, EfxNode_ProcessActivationSlots.c:27,
EfxCommand_EnsureNodeTransformTree.c:18, and EfxCommand_StartPlayback.c:73
and EfxCommand_ActivateScheduledNode.c:14-15, which pass the entry to
EfxCommand_EnsureNodeTransformTree), element table
(EfxNode_ActivateFromResources.c:23 only) and transform table
(EfxTransform_Create.c:11 only), besides the Bind, Copy, Allocate and table
init / clear / release functions. The copies are node instance +0xec /
+0xf0 (EfxNode_Initialize.c:94, :100), element instance +0xc / +0x10
(EfxElement_InitializeCommonState.c:23, :25) and transform instance +0xe0
(EfxTransform_Create.c:35). Read line by line: the relocators, every
EfxNode_* function that uses +0xec, the emitters, EfxElement_Initialize-
and UpdateCommonState, the sprite initialiser, updates and draw, the mesh
initialiser and curve update, Curve_Evaluate*, and the transform update,
init and evaluate functions. Covered only by a struct-view index (clang
record layouts of each source's views for the ARM target, with the lines
that use each field) and a grep for raw offsets from the resource pointer
(`elementResource`, `resourceParameters`, `effectDefinition`,
`componentResourceData`, `resource`, `nodeResource` with `+ 0x` or `[0x`):
the mesh and orthographic draws, Efx_DrawTexturedMeshResource, the OAM,
BG3, ribbon and dual-screen handlers, BattleEffectActorPaletteRuntime.c
and EfxElementSceneColor.c. A byte listed as "no reader found" may still
be read there through another pointer name. ROM bytes and bits that vary
without a reader: node +0x224, node kind 2 +0x25a/+0x25b, element kind 2
+0x171, kind 0xd +0x153, kind 0xe +0x151-+0x153, kind 0x10 +0x1a5, kind
0xa2 +0x3ad-+0x3af, attachment descriptor +0x34, +0x36, +0x3f, +0x40, and
the per-kind bits named in the tables (unproven: they may be editor data).
The handlers of the kinds the ROM never uses (node 6, 8; element 0xd2,
0xd6; transform 3) were not traced beyond their relocators.

## Not covered

Which payload a VM element draws beyond the resource numbers above, and
the mesh vertex formats.

# Display resources: .ebn and .obn

A display is one `.ebn` file (a tree of 0x3c-byte records that are both
nodes and keyframes; the code calls it the node or animation resource) and
one `.obn` file (texels, a palette and a table of image entries; the
entry, image or display resource). The `.ebn` names `.obn` entries by
index. Tool: `tools/ffta2obn.py` (`list`, `info PATH|ID`, `check`). It
writes nothing.

Source files below are in `src/main/`. "no reader found" means no source
reads the bytes; the meaning of such a field is not known.

## Loaders

Every path has one `%s`, the language code: `us`, `de`, `es` or `fr`
(Language_GetResourceCode.c:12-22). Three code paths load the files.

**Resource request window.** Each sequence builder copies an `.ebn` and an
`.obn` path format out of `gUiWindowSharedTextChoiceAndSequenceStorage`
(0x0211dee8; the words at +0x08..+0x24, +0x48 and +0x4c are relocated to
the strings, config/usa/arm9/relocs.txt `from:0x0211def0`..`0x0211df34`)
into request words +0 and +4. `UiWindow_HandleResourceRequestDisplayMessage`
passes both to `ResourceLoad_Start` as type 7 with heap 0xff
(UiWindow_HandleResourceRequestDisplayMessage.c:53-60); type 7 prints the
format with the language code, opens the file, allocates its whole size
(heap 0xff becomes 5) and reads it (UiWindowResourceLoadRuntime.c:794-805).
`UiWindow_InitializeResourceRequestDisplay` takes payload 0 as the `.ebn`
and payload 1 as the `.obn` (UiWindow_InitializeResourceRequestDisplay.c:92-93),
allocates texels and palette (:96-99) and the instance (:100-112) and calls
`Graphics_InitializeDisplayInstance` (:118). Text bindings name records by
index (:124-131).

**Law presentation.** `BattleVisual_RunUnitPresentationSequence` prints
both paths and reads each whole with `File_ReadAllocated`
(BattleVisual_RunUnitPresentationSequence.c:72-75), then allocates and
initializes the same way (:78-84).

**Battle indicators.** `BattleVisual_LoadIndicatorDisplayResources` prints
`battle/st_num/%s/%s` with the language code and each of the 8 names in
`gBattleVisualIndicatorResourceNames` and reads them into context
+0x6bc + 4*i (BattleVisual_LoadIndicatorDisplayResources.c:36-50). It
uploads the texels and palette of name 5 (`bt_num.obn`, :51-56) and the
palette of name 6 (`ST_00.obn`, :57-59). The texels of `ST_00.obn` are
uploaded one entry at a time by `BattleVisual_AcquireDisplayResource`
(BattleVisual_AcquireDisplayResource.c:29-32; entry 0x54 at load,
BattleVisual_LoadIndicatorDisplayResources.c:60). Instances are built by
`BattleVisual_CreateDisplayInstance` (BattleVisual_CreateDisplayInstance.c:23-36),
which never calls `Graphics_InitializeDisplayInstance`.

| .ebn | loaded with | pairing evidence |
|---|---|---|
| `battle/bt_title/%s/Title_Quest.ebn` | `Title_Quest.obn` | UiWindow_BuildEntryTitleSequence.c:26-27 (+0x08, +0x0c) |
| `battle/bt_title/%s/Battle_Start_1.ebn` | `Battle_Start_1.obn` | UiWindow_BuildBattleStartBannerSequence.c:32-33 (+0x10, +0x14) |
| `battle/bt_title/%s/Battle_Start_2.ebn` | `Battle_Start_1.obn` | UiWindow_BuildBattleStartTextSequence.c:41-42 (+0x18, +0x1c) |
| `battle/bt_title/%s/Battle_Start_3.ebn` | `Battle_Start_2.obn` | UiWindow_BuildTimedBattleStartSequence.c:40-41 (+0x20, +0x24) |
| `battle/bt_title/%s/GameOver.ebn` | `GameOver.obn` | UiWindow_BuildGameOverSequence.c:46-47 (+0x48, +0x4c) |
| `battle/low/laweff/%s/Law_Ihan.ebn` | `Law_Ihan.obn` | BattleVisual_RunUnitPresentationSequence.c:72-75 |
| `battle/st_num/%s/bt_num.ebn`, `bt_num_dmg.ebn` (names 0, 1) | `bt_num.obn` (5) | BattleVisual_CreateNumericDisplayInstance.c:18-19 |
| `ST_bad.ebn`, `ST_good.ebn`, `Efe_Moji.ebn`, `Efe_Moji_2.ebn` (2, 3, 4, 7) | `ST_00.obn` (6) | BattleVisual_CreatePositionedResourceDisplay.c:23-39 |

## Display instance

`Graphics_InitializeDisplayInstance` stores the `.obn` in instance word 0,
the `.ebn` in word 1, the root node at +0x20 in word 2, the texel VRAM base
in word 4 and the palette base in word 5; it queues the texel and palette
blocks and builds the nodes with their palette buffers placed after the
`.obn` palette (Graphics_InitializeDisplayInstance.c:8-15). The build
starts at record 0 (Graphics_BuildDisplayInstanceNodes.c:6-7) and makes one
0x3c-byte runtime node per record reached through child and sibling
links, holding the record index as its id
(Graphics_BuildDisplayInstanceTree.c:72-97; looked up by id,
Graphics_FindDisplayTreeNode.c:7). A node whose record has bit 26 clear
gets a palette buffer of 2 bytes per colour of the largest entry named by
any keyframe of it with a palette effect mode
(Graphics_BuildDisplayInstanceTree.c:50-83). The
instance size is that total plus 0x20, the palette size the colour part
alone (Graphics_CalculateDisplayTreeStorageSize.c:28-61,
Graphics_CalculateDisplayInstanceStorageSize.c:5,
Graphics_CalculateDisplayPaletteBufferSize.c:5).

## .ebn header

| offset | size | field | read at |
|---|---|---|---|
| 0x00 | 2 | u16; equals the record count in every file (`check`) | no reader found |
| 0x02 | 2 | u16 record array offset / 16 (2 in every file) | Graphics_GetDisplayResourceNodeArray.c:4 |
| 0x04 | 4 | f32 duration | UiWindow_InitializeResourceRequestDisplay.c:94, BattleVisual_CreateDisplayInstance.c:28, BattleVisual_RunUnitPresentationSequence.c:76, Graphics_TraverseAnimatedDisplayNodes.c:152-155 |
| 0x08 | 0x18 | NUL-terminated file name ending `.obn`, zero filled | no reader found |
| 0x20 | 0x3c each | records | Graphics_GetDisplayResourceNode.c:6 |

The duration ends the request window (UiWindow_HandleResourceRequestDisplayMessage.c:82,
:102), the law presentation clock (EventAudio_RunDelayedSoundEffectTask.c:31)
and an indicator's animation (BattleVisual_ProcessIndicatorQueues.c:81).
A record index of 0xffff is "none" (Graphics_GetDisplayResourceNode.c:5);
no reader checks an index against the file size.

## .ebn record (0x3c bytes)

Keyframe times are compared with the clock the caller passes to the draw
(the request window advances it by 1/60 per frame,
UiWindow_HandleResourceRequestDisplayMessage.c:97). A node record is the
record a tree link names; it heads that node's keyframe chain.

| offset | size | field | read at |
|---|---|---|---|
| 0x00 | 4 | u32 flags, below | |
| 0x04 | 4 | f32 scale x | Graphics_TraverseAnimatedDisplayNodes.c:204, :232 |
| 0x08 | 4 | f32 scale y | Graphics_TraverseAnimatedDisplayNodes.c:205, :233 |
| 0x0c | 2 | s16 translation x | Graphics_TraverseAnimatedDisplayNodes.c:199, :227 |
| 0x0e | 2 | s16 translation y | Graphics_TraverseAnimatedDisplayNodes.c:200, :228 |
| 0x10 | 2 | s16 translation z | Graphics_TraverseAnimatedDisplayNodes.c:201, :229 |
| 0x12 | 2 | s16 translation x before rotation | Graphics_TraverseAnimatedDisplayNodes.c:202, :230 |
| 0x14 | 2 | s16 translation y before rotation | Graphics_TraverseAnimatedDisplayNodes.c:203, :231 |
| 0x16 | 2 | s16 variant id, matched against the draw call's variant | Graphics_TraverseAnimatedDisplayNodes.c:170, :189 |
| 0x18 | 2 | s16 text alignment width (alignment mode 1) | Text_UpdateLineListEntryScreenPosition.c:59 |
| 0x1a | 2 | u16 | no reader found |
| 0x1c | 4 | f32 rotation, degrees | Graphics_TraverseAnimatedDisplayNodes.c:198, :226 |
| 0x20 | 4 | u32 `.obn` entry index, 0xffffffff none | Graphics_TraverseAnimatedDisplayNodes.c:305, Graphics_BuildDisplayInstanceTree.c:59, Graphics_CalculateDisplayTreeStorageSize.c:42 |
| 0x24 | 2 | u16 vertex colour, 5:5:5 | Graphics_TraverseAnimatedDisplayNodes.c:206-208, :234-237 |
| 0x26 | 2 | u16 palette effect colour, 5:5:5 | Graphics_TraverseAnimatedDisplayNodes.c:214-216, :262-266 |
| 0x28 | 4 | f32 keyframe time | Graphics_TraverseAnimatedDisplayNodes.c:166, :191, :197, :218-220 |
| 0x2c | 2 | u16 first child record | Graphics_BuildDisplayInstanceTree.c:87-89, Graphics_CalculateDisplayTreeStorageSize.c:56 |
| 0x2e | 2 | u16 | no reader found |
| 0x30 | 2 | u16 next sibling record | Graphics_BuildDisplayInstanceTree.c:95, Graphics_CalculateDisplayTreeStorageSize.c:57 |
| 0x32 | 2 | u16 | no reader found |
| 0x34 | 2 | u16 next keyframe record | Graphics_TraverseAnimatedDisplayNodes.c:160, :183, :192; Graphics_BuildDisplayInstanceTree.c:67 |
| 0x36 | 2 | u16 | no reader found |
| 0x38 | 2 | u16 next variant record | Graphics_TraverseAnimatedDisplayNodes.c:174, :184; Graphics_BuildDisplayInstanceTree.c:64 |
| 0x3a | 2 | u16 | no reader found |

In every file each of +0x2e, +0x32, +0x36 and +0x3a holds the index of the
record whose link just before it (+0x2c, +0x30, +0x34, +0x38) names this
record, or 0xffff when none does (`check`, 4944 of 4944).

| flag bits | field | read at |
|---|---|---|
| 0-4 | palette effect strength | Graphics_TraverseAnimatedDisplayNodes.c:211, :240 |
| 5-8 | palette effect mode: 0 none, 1 add, 2 subtract, 3 multiply, 4 blend toward the effect colour scaled by its `Color_GetWeightedGrayLevel` | Graphics_TraverseAnimatedDisplayNodes.c:210, :325-361; Graphics_DrawDisplayNodeTextureRects.c:142; Graphics_BuildDisplayInstanceTree.c:58 |
| 9-13 | alpha 0-31, scaled by the parent's | Graphics_TraverseAnimatedDisplayNodes.c:209, :238 |
| 14-15 | text alignment mode (1 and 2 shift the line) | Text_UpdateLineListEntryScreenPosition.c:57-63 |
| 16-22 | | no reader found |
| 23 | node record: wrap the clock at its largest keyframe time | Graphics_TraverseAnimatedDisplayNodes.c:158-181 |
| 24 | node record: wrap the clock at the file duration | Graphics_TraverseAnimatedDisplayNodes.c:151-156 |
| 25 | | no reader found |
| 26 | node record: no palette buffer, not drawn | Graphics_BuildDisplayInstanceTree.c:51, Graphics_CalculateDisplayTreeStorageSize.c:34, Graphics_DrawDisplayNodeTextureRects.c:107 |
| 27-31 | | no reader found |

**Evaluation.** For each node, `Graphics_TraverseAnimatedDisplayNodes`
walks the keyframe chain (+0x34) from the node's record; at each keyframe
it takes the first record in the variant chain (+0x38, starting with the
keyframe itself) whose variant id equals the requested one, else the
keyframe (:183-190). The last keyframe before the clock is the start and
the next is the end (:191-197); values are interpolated linearly by time
(:217-276), rotation the short way round (:269-274). The start keyframe's
entry index plus a per-node offset picks the `.obn` entry (:305; the
offset is a digit for number displays, Graphics_SetDisplayInstanceNumber.c:30).
With a palette mode, a palette buffer and a non-null entry, the entry's
colours are recomputed and queued (:313-375). Children follow (:381-383).

## .obn header

| offset | size | field | read at |
|---|---|---|---|
| 0x00 | 2 | u16 texel block offset / 16 | Graphics_QueueDisplayTextureUpload.c:7, Graphics_QueueDisplayResourceEntryTransfer.c:9 |
| 0x02 | 2 | u16 texel block size / 16 | Graphics_QueueDisplayTextureUpload.c:8, UiWindow_InitializeResourceRequestDisplay.c:96, BattleVisual_RunUnitPresentationSequence.c:78, BattleVisual_LoadIndicatorDisplayResources.c:51 |
| 0x04 | 2 | u16 palette block offset / 16 | Graphics_QueueDisplayPaletteUpload.c:7, Graphics_TraverseAnimatedDisplayNodes.c:317 |
| 0x06 | 2 | u16 palette block size / 16 | Graphics_QueueDisplayPaletteUpload.c:8, Graphics_InitializeDisplayInstance.c:15, UiWindow_InitializeResourceRequestDisplay.c:98, BattleVisual_RunUnitPresentationSequence.c:79, BattleVisual_LoadIndicatorDisplayResources.c:54, :57 |
| 0x08 | 4 | u32 entry table offset | Graphics_GetDisplayResourceEntry.c:7 |
| 0x0c | 4 | u32 entry count; an index at or past it gives no entry | Graphics_GetDisplayResourceEntry.c:6 |

The entry table is one u16 per entry, the entry's offset from the start of
the table (Graphics_GetDisplayResourceEntry.c:8). The texel block is
uploaded to the instance's texel base, the palette block to its palette
base (Graphics_QueueDisplayTextureUpload.c:7-8, Graphics_QueueDisplayPaletteUpload.c:7-8).

## .obn entry

| offset | size | field | read at |
|---|---|---|---|
| 0x0 | 1 | u8 colour count | Graphics_TraverseAnimatedDisplayNodes.c:372, :374; Graphics_BuildDisplayInstanceTree.c:61; Graphics_CalculateDisplayTreeStorageSize.c:44 |
| 0x1 | 1 | u8 texel format selector 0-4 | Graphics_DrawDisplayNodeTextureRects.c:109-130, :160-170; Graphics_CalculateDisplayTextureBytes.c:8-14 |
| 0x2 | 2 | u16 palette offset / 16 inside the palette block | Graphics_DrawDisplayNodeTextureRects.c:145, Graphics_TraverseAnimatedDisplayNodes.c:317 |
| 0x4 | 2 | u16 texel offset / 16 inside the texel block | Graphics_DrawDisplayNodeTextureRects.c:150, Graphics_QueueDisplayResourceEntryTransfer.c:11 |
| 0x6 | 2 | s16 rectangle count | Graphics_DrawDisplayNodeTextureRects.c:201, Graphics_CalculateDisplayTextureBytes.c:23 |
| 0x8 + 8*i | 8 | rectangle: s16 x, y, width, height | Graphics_DrawDisplayNodeTextureRects.c:158-196, Graphics_CalculateDisplayTextureBytes.c:19 |

Each rectangle is one textured quad at (x, y) of the given size; its
texels follow the previous rectangle's (Graphics_DrawDisplayNodeTextureRects.c:159-170).
A node with a palette buffer and a palette effect mode draws from its
buffer instead of the entry's palette offset (:142-146); a node's texture
base callback replaces the entry's texel offset (:147-151; set for
`ST_00.obn` displays, BattleVisual_CreatePositionedResourceDisplay.c:50-67).

| selector | `textureFormat` | palette index 0 transparent | texel bytes per rectangle | read at |
|---|---|---|---|---|
| 0 | 2 | yes | w*h/4 | Graphics_DrawDisplayNodeTextureRects.c:110-113, :161-163 |
| 1 | 3 | yes | w*h/2 | :114-117, :164-166 |
| 2 | 4 | yes | w*h | :118-121, :167-169 |
| 3 | 1 | no | w*h | :122-125, :167-169 |
| 4 | 6 | no | w*h | :126-129, :167-169 |

`Graphics_CalculateDisplayTextureBytes` gives the same totals with 0.25,
0.5 and 1.0 in 20.12 fixed point (Graphics_CalculateDisplayTextureBytes.c:8-24);
`check` computes both and finds no difference.

`textureFormat` is the GX TEXIMAGE_PARAM format field: the draw queues the
material (Graphics_DrawDisplayNodeTextureRects.c:197) into a command whose
opcode word is 0x2b2a29 (polygon attributes, texture image parameters,
palette base; GraphicsCommandPrimitiveQueueRuntime.c:184) and whose
texture word carries `textureFormat << 26` (:774). What the hardware does
with formats 2, 3, 4, 1 and 6 (2-, 4- and 8-bit palette indices with the
low bits first, A3I5 and A5I3) is external (GBATEK), not established by
this repository. `ffta2obn.py png` (and `extract_assets.py`, `obn/`)
draws each entry that way, its rectangles at their x, y; the result
matches the emulator's screen where compared (the law violation banner in
`Law_Ihan.obn` entry 0, `tools/movies/quest.jsonl` checkpoint
`law_violated` + 360 frames, frame 59536).

## No reader found

- `.ebn` +0x00 (u16; equal to the record count) and +0x08..+0x1f (name).
- Record +0x1a, +0x2e, +0x32, +0x36, +0x3a.
- Record flag bits 16-22, 25 and 27-31.
- `.obn` alignment padding between the entry table and the first entry.

## ROM statistics

`python3 tools/ffta2obn.py check` (exit 0, 0 failures):

| item | count |
|---|---|
| named paths (19 names x 4 language codes) | 76: 48 `.ebn`, 28 `.obn`; 76 distinct pc.bin refs, 35 distinct contents |
| `.ebn` records | 1236; 0 unreachable from record 0; all links in range, no loops |
| `.ebn` bytes | 62088 in fields with a reader, 13608 in fields without, 0 unaccounted |
| `.ebn` flag bits set with no reader | bit 16 x100, 17 x84, 18 x88, 19 x12, 22 x1212, 25 x32 |
| record values | mode 0 x856, mode 1 x380 (2-4 unused); alignment 1 x28; bits 23, 24 x0; bit 26 x352, each with entry 0xffffffff; +0x1a nonzero x36; variant id 0 x1044, 1 x96, 2 x96 |
| `.obn` entries | 472; selector 0 x340, 3 x92, 4 x40 (1, 2 unused) |
| `.obn` bytes | 254496 in fields with a reader, 16 padding (all zero), 0 unaccounted |
| `.obn` texel and palette bytes no entry covers | 0 and 0 |
| `.obn` block order in every file | header 0x10, texels, palette, table, entries to the end of the file |
| `.ebn` whose +0x08 name is not the `.obn` it is loaded with | 4: `Battle_Start_2.ebn` names `Battle_Start_2.obn` |
| pc.bin entries outside the 76 that parse as `.ebn` / `.obn` | 10 / 10 (no code path names them) |
| idx/pak entries (11820) that parse as either | 0 |

`ffta2fs.py list` shows hundreds of other `.ebn`/`.obn` names: they are
printf expansions of the formats above with every token in the code
(`bt_title/mU/...`, `com_figure/...`) that land on unrelated refs through
the 10-bit path hash (archive.md). Only the language codes are passed
(UiWindowResourceLoadRuntime.c:796, BattleVisual_LoadIndicatorDisplayResources.c:39).

# Text windows: what a native widget reads

One reusable text-window widget for the native one-screen UI: where the
game keeps the text, reveal, choices, placement and inputs of its four
text-window families, and how to read them without calling game code.
Paths are `src/main/` unless they say otherwise; `symbols.txt` is
`config/usa/arm9/symbols.txt`. Keys are REG_KEYINPUT bits (A 0x1, B 0x2,
Right 0x10, Left 0x20, Up 0x40, Down 0x80); touch flags 1 down, 2 release,
4 new press (shop.md header).

## 0. The common carrier: TextObject rows

Every Obj window (kinds 0-2) shows its text as TextObject records, one per
row. The row text in a TextObject is already expanded: substitutions
(code 10) resolved, control codes removed. Read it there instead of
re-resolving.

| what | where | evidence |
|---|---|---|
| list of all TextObjects | `gTextObjectLists` 0x021299d0 (symbols.txt:7923): +0 head ptr; record +4 next, +8 id (s16) | TextObject_FindById.c:3-17, TextObject_CreateFromParameters.c:84-90 |
| record size | 0x158, heap 3 | TextObject_CreateFromParameters.c:133-138 |
| +0x0a / +0x0c | x, y (s16), absolute 256x192 pixels, already shifted for alignment | :143-144, :274-282; TextEncodingAndInlineGraphics.c:594-599 |
| +0x10 | z (s32) | :145 |
| +0x1c | row start delay (s32); row draws nothing while != 0 | TextEncodingAndInlineGraphics.c:584, :655-659 |
| +0x20 bit 0 | visible | TextEncodingAndInlineGraphics.c:583; TextObject_SetVisibleById.c:14 |
| +0x24 + 4i | glyph slot i: u8 x offset from +0x0a; u16 at +2: bits 0-9 reveal countdown (glyph drawn when 0), bits 10-14 palette offset, bit 15 occupied (slots run while occupied) | TextObject_CreateFromParameters.c:9-15, :214-229; TextEncodingAndInlineGraphics.c:609-642 |
| +0x11c | text: u8*, 0-terminated glyph bytes only; byte i is slot i | :147, :214, :235-243 (copied unless equal to the source line including its terminator, TextEncodingAndInlineGraphics.c:342-354) |
| +0x120 | owner Obj window (or 0); timers advance only while owner +0x270 bit 1 set and bit 3 clear | TextObject_UpdateListRevealTimers.c:30-37; Obj_BuildWindowTextPage.c:268 |
| +0x124 / +0x126 | vertex colour (u16 BGR555, 0x7fff normal, 0x4210 disabled choice) / polygon alpha (u8) | :270-271; Obj_DrawChoiceIndicators.c:27, :30 |
| +0x128 + 8i, i < 4 | inline graphic (code 11): u32 id, u8 x off, u8 y off, bit 0 of +6 occupied; drawn when visible and +0x1c == 0 | :185-198; TextObject_DrawListWithInlineGraphics.c:89-107 |

Glyph i: draw `text[i]` (font record `text[i]-1`, port/ui/font.h) at
(x + slot[i].xOffset, y) with palette offset `slot[i] bits 10-14` when
`(slot[i] & 0x3ff) == 0`. Reveal progress = count of leading slots with
countdown 0. The countdown is cumulative (glyph n waits the sum of the
per-byte delays before it, Obj_BuildWindowTextPage.c:213-221, :264), so
revealed glyphs are always a prefix.

## 1. Message (kind 0) and framed (kind 1) windows

Walk: `gObjManager` 0x021299e8 (symbols.txt:7929) +4 -> list, list+0 head,
window +4 next (Obj_DrawAll.c:9-20); +0xc kind. Base layout and the text
state at +0x274 are in include/obj_window.h.

| question | answer | evidence |
|---|---|---|
| message id kept? | no. The creator copies the record to the heap (Msg_CopyRecord) or borrows an ev_msg/table pointer; no window field holds the id | MsgGroupEventMessageRuntime.c:319-343, :367-400; MenuText_OpenMessageWindow.c:55-56; UiWindow_StartLoadedMessageRequest.c:33-38 |
| current page text | built rows = TextObjects. Kind 0: ids s16[3] at +0x354; kind 1: ids s16[10] at +0x354 (secondary s16[10] at +0x368 from Obj_SetFramedWindowTextLines); -1 = none | Obj_BuildWindowTextPage.c:293-294, :318; obj_window.h ObjMessageWindow / ObjFramedWindow |
| rest of the message | text +0x08 (`textBuffer`): bytes after the current page, +0x04 their count (s16), +0x0c next-page cursor; owned copy or pointer into the source; 0 when no page follows | Obj_BuildWindowTextPage.c:380-427; ObjMessageMarker.c:144-152 |
| substitutions (code 10) | resolved while the page is built (Text_ResolveSubstitution, which calls Msg_GetString) and copied into the row; read TextObject +0x11c. Unbuilt pages still hold raw code 10 | Obj_BuildWindowTextPage.c:134-161; Text_ResolveSubstitution.c:18-116 |
| inline graphics (code 11) | TextObject +0x128 slots, x from the glyph before | TextObject_CreateFromParameters.c:185-198 |
| rows per page | kind 0: 3 plus one per choice-control row, then the page breaks; kind 1: up to code 1 (`{end}`), max 10 ids | Obj_BuildWindowTextPage.c:408-427, :380 |
| row position | kind 0: x 8 (0x40 with face) for placements 0/2, 0x114 - width for 1/3; y = window.y + 7 + 16*row. Kind 1: x = window.x + 8 (centred when +0x270 bit 7); y = window.y + 4 (+13 with a title) + 16*row | Obj_BuildWindowTextPage.c:271-312 |
| page state | text +0x14 (s32): 0 opening delay, 1 revealing, 2 page shown, 3 building next page, 4 done, 5 timed pause (code 6), 7 choosing, 8 waiting for outside resume (code 9) | ObjMessageMarker.c:58-171 |
| waits for A? | state 2 with text +0x10 (`pageAdvanceMode`) 1 or 2 (codes 3, 2): waits for A, B too when text +0xdc bit 3, a new touch on no other hit rect unless +0xdc bit 4; nothing when +0xdc bit 1. Mode 0: auto after 60 frames. Kind 1 with +0x38c bit 0 clear: waits until its owner closes it | ObjMessageMarker.c:48-57, :104-106, :120-142 |
| A while revealing | fast-forwards the page | ObjMessageMarker.c:101 |
| "more" marker | kind 0 only: drawn when pageAdvanceMode == 1, state == 2, no choices; x = window.x + (width - face - 0x14)/2 - markerW/2 (+0x14 for placements 1/3; face = 0x40 when +0x360 != 0), y = window.y + 0x32 + bounce; texture rect 2 of `gObjBouncingMessageMarkerTextureNameStorage`. Kind 1 draws none | Obj_DrawMessageWindow.c:12-13; ObjMessageMarker.c:285-350; Obj_DrawFramedWindow.c:6-15 |
| kind 0 size/placement | width = record maxLineWidth + 0x1c (+0x54 with face), at least 0x88, or the requested width; height 0x40; +0x35c placement 0 top-left, 1 top-right, 2 bottom-left, 3 bottom-right (y = offset or 0xc0 - 0x40 + offset); slides in by 0x18/frame to x 0 or 0x100 - width | Obj_CreateSideSlidingMessageWindow.c:51-76; Obj_UpdateMessageWindow.c:15-34 |
| kind 1 size/placement | +0x37c size mode: width content + 0x10 / height 16*lines + 8 (+0x11 with title) or fixed; x/y 0x7fff = centred, else y from top (anchor 0/1) or bottom (2/3); frame style 2 forces x 0, width 0x100; frame style 1 draws no frame; transition 1 scales +0x1a8 0 -> 0x1000 | Obj_CreateFramedWindow.c:99-167; Obj_UpdateFramedWindow.c:20-35; Obj_DrawFramedWindow.c:8-10 |
| speaker name | no field; not established whether names are part of the message text (section 3) | |
| face | kind 0 only: +0x360 != 0 draws `EventScript_DrawChoiceFaceTexture` at (x, or x + width for placements 1/3; y + height - 6) | Obj_DrawMessageWindow.c:14-25 |
| title | base +0x1b0 titles[0].titleSelector > 1 draws a title texture (UiTexture_FindWindowTitle), not text | Obj_DrawWindowFrame.c:84-85; Obj_CreateFramedWindow.c:60-96 |
| choices | text +0xa4 ObjWindowChoiceState: count, selected (+0xa6), disabled flags (+0xb4 + 4i bit 0), row TextObject ids (+0xac); cursor drawn at row x - 12, y + 4; selected row palette 9, disabled colour 0x4210 | ObjMessageMarker.c:111-118, :172-246; Obj_DrawChoiceIndicators.c:24-79 |
| choice result | statusCode +0x1a4: 7 chosen, 8 disabled pick, 9 cancelled (B unless +0xdc bit 2), 10/11 moved up/down, 12/13 left/right; one update only, then 3 and the close (4, 5). Index = selected (+0xa6) | ObjMessageMarker.c:199-245; Obj_UpdateMessageWindow.c:36-42; Obj_GetChoiceIndexById.c:9-10 |
| choice touch | hit rects at base +0x19c (HitRectSet, storage 1): row x .. x + width - reduction, y .. y + 16, flag 1; press selects, release on the selected row = A, release outside = B | Obj_BuildWindowTextPage.c:122, :371-377; ObjMessageMarker.c:175-198 |

Lifecycle (+0x1a0) and status: 1 opening (status 1), 2 open (status 2,
then 3 while text runs), 3 closing (status 4), then status 5 and destroy
(kind 0) or update/draw disabled (kind 1)
(Obj_UpdateMessageWindow.c:8-66, Obj_UpdateFramedWindow.c:13-65,
Obj_UpdateAllAndCollectBounds.c:28-40).

## 2. List windows (kind 2)

| question | answer | evidence |
|---|---|---|
| row text | `primaryRowTextObjects[i]` +0x274 (TextObject *, not ids), `secondaryRowTextObjects[i]` +0x474 (right column or formatted value); read +0x11c as in section 0 | Obj_BuildListTextRows.c:155, :175; obj_window.h ObjListWindow |
| message ids | not kept; the create input (row data, caller stack) holds text pointers only | Obj_BuildListTextRows.c:104, :127; obj_window.h ObjListWindowRowData |
| row count / visible rows | +0x68c choiceCount, +0x68d visibleChoiceRowCount | Obj_BuildListTextRows.c:96; Obj_InitListHitRects.c:34 |
| cursor | +0x68e selectedChoice, +0x68f row within view; first visible = selected - rowWithinView; cursor drawn on row rowWithinView unless status 1 | Obj_GetChoiceIndexById.c:11; Obj_DrawListWindow.c:151-186 |
| row y | TextObject y (rows scroll by moving TextObjects; +0x688 pixels left in a scroll); only rows in view are visible | Obj_BuildListTextRows.c:121-153; Obj_ProcessListInput.c:223, :283-290 |
| disabled rows | +0x79c + i bit 0; A on one gives status 8. Dimming, if any, is in the row TextObject colour set by the caller | Obj_SetChoiceDisabled.c:10-12; Obj_ProcessListInput.c:101-107 |
| item ids | +0x69c u16[0x80] per row | Obj_BuildListTextRows.c:180 |
| title | titles[0/1] (+0x1b0, +0x20c) texture quads (selector > 1); titles[1].rowIndex +0x264 starts a second block 14 px lower | Obj_ConfigureListWindowTitleGraphics.c:43-80; Obj_DrawListWindow.c:155-159 |
| frame/layout | +0x67c listLayoutMode 0-2 (row y insets), +0x684 frame style | Obj_BuildListTextRows.c:131-153 |
| status | +0x1a4 set to 3 each input frame, then 7 confirm, 8 disabled, 9 cancel, 10/11 moved; close 4 -> 5. Lifecycle 4 = taking input; input only while +0x270 bit 4 (current) | Obj_ProcessListInput.c:43, :55, :74-120; Obj_UpdateListWindow.c:88-138 |
| keys | +0x82c confirm mask, +0x82e cancel mask, +0x830 last key; Up/Down move | Obj_ProcessListInput.c:101-121 |
| hit rects | +0x19c -> HitRectSet (storage 0, 0x02131198): rows flag 1 (x .. x + width (-0x12 with scrollbar), row y .. y + 16), scrollbar flag 2 | Obj_InitListHitRects.c:18-48 |
| touch | press/hold on a row selects; release on the selected row = confirm; release outside after an outside press = cancel unless +0x907 | Obj_ProcessListInput.c:58-99 |

HitRectSet (0x144 bytes, `gHitRectsIndexedStorage` 0x02131198,
symbols.txt:8167; index n at +n*0x144): 16 x {s32 x0, y0, x1, y1, flags},
inclusive, clamped to 256x192; +0x140 count (s16), +0x142 enabled
(TouchHitRectRuntime.c:4-18, :151-185, :188-208).

## 3. Story dialogue (event scripts)

Event dialogue uses the same Obj windows; the widget of sections 0-1
covers it. Opcode table: EventScriptOpcodeTable.c (index = line - 191).

| opcode | window | text | placement / face | evidence |
|---|---|---|---|---|
| 0x08 unit, 0x4b template ("choice window") | kind 0 side-sliding | ev_msg record `cmd[2..3]` (borrowed pointer, not copied) | `cmd[5]`/`cmd[6]` bits 0-3 placement (0xf = from the unit's facing), bit 4 face; y offset 0x12 for placements 0/1 | EventScript_CreateChoiceWindowTask.c:32-86; EventScript_UpdateChoiceWindowTask.c:26-33 |
| 0x59 message window | kind 1 framed, centred, y = (s8)`cmd[6]` + 0x10 | ev_msg record | no face; framed style: sizeMode 1, title selector = code + 1; else frameStyle 1 (no frame), height 0x38 | EventScript_UpdateMessageWindowTask.c:51-71 |
| 0x7a / 0xb3 argument windows | kind 1 | message 0x909b + n (Msg_CopyRecord) or ev_msg index `cmd[4..5]` | | EventScript_UpdateArgumentMessageWindowTask.c:45-80 (agent read) |

Which opcode ordinary story lines use is not established (needs the
script data).

| question | answer | evidence |
|---|---|---|
| raw message | `gEventResources` 0x0212ef38 (symbols.txt:8009) +0x14 = ev_msg table (-1 when none); record i: u32 length at +2+10i, u32 offset at +6+10i | EventScriptArchiveResources.c:106-125; MsgGroupEventMessageRuntime.c:388-400 |
| current line | rows in TextObjects (section 0); unread pages via text +0x08 pointing into the ev_msg buffer | Obj_BuildWindowTextPage.c:380-427 |
| record index | task context +0x10 (u16); context = TaskRecord +0x08; find the task by walking `gTaskListHead` 0x02125a28 (symbols.txt:7702) for entry point `EventScript_UpdateChoiceWindowTask` 0x02099f1c (symbols.txt:3622) or `EventScript_UpdateMessageWindowTask` 0x0209a114 (:3624); window id at context +0x08 | EventScript_UpdateChoiceWindowTask.c:4, :32-33; include/task.h:10-23 (agent read) |
| speaker name | no field in task, window or record; whether names sit in the text, or in the framed window's title texture (`gEventScriptMessageWindowTitle*` names), is not established | EventScript_UpdateMessageWindowTask.c:32-38, :60 |
| face | kind 0 only. One shared texture: `gEventMessageTaskState` 0x0212eff8 (symbols.txt:8016) +0x10 -> UiTextureCacheEntry, name "face%03d" at +0x1c, +0x0c bit 0x8000 flipped (odd placement). Face id = unit data property 0x4f or 0x50 | EventScript_CreateChoiceWindowTask.c:37-43, :81-86; UiTexture_RequestFaceById.c:16-20; EventScript_EnsureChoiceFaceTexture.c:9 |
| box placement | kind 0 +0x35c (0 top-left, 1 top-right, 2 bottom-left, 3 bottom-right); kind 1 y | section 1 |
| reveal / more / wait | section 1 (text state +0x288, marker on kind 0) | ObjMessageMarker.c:58-171 |
| choices | in the text (codes 7/8), section 1; the task copies the index on status 7 (kind 0) or 5 (kind 1) to the script manager (`gEventScriptManagerControl` 0x0212eec8 -> +0x498, agent read) | EventScript_UpdateChoiceWindowTask.c:38-44; EventScript_UpdateMessageWindowTask.c:77-83 |
| close | text done -> window closes, status 5, destroyed; Obj_GetStateById then 6 and the task finishes | Obj_UpdateAllAndCollectBounds.c:28-40; Obj_GetStateById.c:9 |

Battle unit lines (groups 40 and 51): `gEventMessageTaskState` +0x0c
task, its context: +0x08 window id (after state 1), +0x10 group, +0x14 u16
message id (a msg-group id, so `text_message(id / 1000, id % 1000)` works),
+0x16 placement, +0x17 face; kind 0 window, owned Msg_CopyRecord text
(include/event_message_task.h:18-29;
EventMessage_UpdateGroup40UnitMessageTask.c:37, agent read). The
segmented text panel (+0x08) is a UiObj, not an Obj window.

Screen: Obj windows and TextObjects draw through the 3D engine
(Obj_DrawWindowFrame.c:48-93, TextEncodingAndInlineGraphics.c:586-644), so
they are on engine A. `Graphics_InitDisplayState` clears POWCNT1 bit 15
(Graphics_InitDisplayState.c:12), which by GBATEK puts engine A on the
bottom screen; DualScreen3DRuntime.c and ov004 toggle it, so the physical
screen per scene is not established here.

## 4. Text panels (gUiWindows)

Small button panels (e.g. an item-info button), drawn as UiObj layout
elements, not Obj windows. shop.md:39 is confirmed; the extra fields:

| field | where | evidence |
|---|---|---|
| ctx | `gUiWindows` 0x02131644 (symbols.txt:8187) +0x14; 0 = no panels | UiTextPanel_FindById.c:21 |
| group offsets | ctx+0x7c: s16 {x, y} for groups 0-2 | UiTextPanel_SetGroupOffset.c:9-10 |
| panels | ctx+0x8c + 4i, i < 6: 0x1d0-byte UiObj | UiTextPanel_HandleGroupMessage.c:38-59 |
| x, y / w, h | panel +0x1c/+0x1e (rewritten on each show) / +0x20/+0x22 (s16) | UiTextPanel_PositionForMessage.c:86-98, :123-125; UiTextPanel_HandleMessage.c:77 |
| visible | +0x78 bit 2 (UiObj visible); drawn only when set | include/ui_object.h:100; UiObj_RenderMatchingRootTrees.c:54-55 |
| id / state | +0x7c (s32) / +0x80 u8: 0 idle, 1 showing, 2 shown and touchable, 3 hiding | UiTextPanel_HandleMessage.c:65, :86, :94, :122 |
| slot / message | +0x81 vertical slot 0-2 / +0x82 u16 message id (0xffff after SetStringById) | UiTextPanel_AssignMessageAndShow.c:34-35; UiTextPanel_SetStringById.c:13 |
| layout / group / palette | +0x84 layout id (9, 0xa, 0xb), +0x86 group (s8), +0x87 frame palette (4 for 0x23ca, 0x2339) | UiTextPanel_HandleMessage.c:68-69; AssignMessageAndShow.c:45-51 |
| +0x88 bits | 0-7 press-flash state, 16 touch enabled, 17 inactive, 18 dimmed, 19 fixed position, 20 fire on press (0x23dd) | IsInUse.c:3-12; PollTouchState.c:26-35; SetNormalBrightness.c:25-35 |
| text | element 2 (UiTextElement) +0x20: pointer to the encoded message from Msg_GetString, raw (codes kept) | AssignMessageAndShow.c:38-43; UiText_SetMessage.c:19 |
| button glyphs | inline code 11 in the message text, no separate field. Messages 0x23de/0x23df show `gUiTextPanelSpecialMessageStringStorage` 0x0211e0d0 (bytes cb 05 00 = `{icon:5}` alone), not their table text | AssignMessageAndShow.c:39-40 |
| hit rect | +0x8c HitRectSet, one rect flag 1, built when shown (state 2), removed on hide | UiTextPanel_HandleMessage.c:88-95, :120-122; UiTextPanel_GetBounds.c:30-43 |
| touch result | release inside = 3 (when bit 20 clear), press/repeat inside = 4, held inside = 1; 0 while touch disabled or a key is held | UiTextPanel_PollTouchState.c:17-41 |

Frame elements 0/1 and the text alignment come from
`gUiWindowSharedHelpLayoutResource` 0x0212f280 (symbols.txt:8044), whose
descriptor format is undocumented (shop.md gaps). Slide in/out: 6 frames,
x offset +-128 (UiObj_ConfigureTransitionSlot.c:7-37, per the agent's
read of 0x0211b0b0/0x0211b0c0).

## 5. Read recipes

Obj windows (kinds 0-2), each frame:

1. `list = *(u32 *)(0x021299e8 + 4)`; `w = *(u32 *)list`; follow `w+4`
   until 0. Skip kind 3.
2. Open and visible: base +0x270 bit 2 (drawEnabled, Obj_DrawWindowFrame.c:47)
   and status +0x1a4 != 5. Lifecycle +0x1a0 1/3 = sliding or scaling
   (draw at +0x10/+0x12 and frame scale +0x1a8 as they are).
3. Frame: rect +0x10 x (s16), +0x12 y (s16), +0x14 width (u16), +0x16
   height (u8); kind 0 placement +0x35c and face +0x360; kind 1 frame style
   +0x388 (1 = no frame); title selector +0x1b0.
4. Rows: kind 0 ids at +0x354 (3 x s16), kind 1 +0x354 and +0x368 (10 x
   s16 each); resolve id -> record by walking `*(u32 *)0x021299d0` (+4
   next, +8 s16 id). Kind 2: pointers at +0x274 and +0x474, `choiceCount`
   +0x68c of them. Draw each record per section 0 when +0x20 bit 0 is set
   and +0x1c == 0.
5. Kinds 0/1 state: text +0x274: +0x14 state, +0x10 page advance mode,
   +0x04 remaining bytes (0 = last page), choices +0x318 count, +0x31a
   selected, +0x320 + 2i row ids, +0x328 + 4i bit 0 disabled.
   Marker (kind 0): mode 1, state 2, count 0.
6. Kind 2 cursor: +0x68e selected, +0x68f row in view, +0x79c + i bit 0
   disabled, +0x698 scrollbar shown.
7. Current window (receives keys): `*(u32 *)(0x021299e8 + 8)` and its
   +0x270 bit 4 (Obj_SetCurrentById.c:10-12).

Inputs to inject: A advances a waiting page or confirms; B cancels a choice
or list (or advances text when +0x274+0xdc bit 3); Up/Down move the
cursor; touch: new press anywhere not on another registered rect advances
text, and choices/rows use the HitRectSet at +0x19c (sections 1-2).

Text panels: ctx = `*(u32 *)0x02131658`; for i < 6 panel =
`*(u32 *)(ctx + 0x8c + 4i)`; show when panel != 0, +0x88 bit 17 clear and
+0x78 bit 2 set. Text = message +0x82 via `text_message(id / 1000,
id % 1000)` (special case 0x23de/0x23df = `{icon:5}`), position +0x1c/+0x1e
plus the layout's element offsets. Tap: release inside the +0x8c rect.

## Gaps

- No Obj window stores its message id; caller-specific globals (task
  context +0x10, `gShopMainMessageWindowId` plus caller logic) are the
  only route to it.
- Speaker names: not established (text, title texture or absent).
- Which event opcode carries ordinary story dialogue; ev_msg record count
  check.
- Window frame, marker, cursor and title textures are named UiTextures
  (`gObjStandardFramedWindowTextureNameStorage`,
  `gObjSideSlidingMessageWindowTextureKeyStorage`,
  `gObjBouncingMessageMarkerTextureNameStorage`, UiTexture_FindWindowTitle);
  their files and the title selector -> image map are not established.
- Text panel layout descriptors (element offsets, alignment) are not
  decoded.
- Whether a substitution's text can contain control codes (it would then
  reach TextObject +0x11c raw): not established.
- Physical screen of engine A per scene.

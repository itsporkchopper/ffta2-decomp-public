# Shell view: per-sub-state inventory

What a native one-screen view (640x360) needs to redraw, or lift, the shell
scenes from RAM reads and to drive them with injected DS input: boot,
title, name entry, save/load, loading, credits and the scene-3 "menu"
state. Same form as shop.md and battle.md. Paths are `src/main/` unless a
module is named. `symbols.txt` is `config/usa/arm9/symbols.txt`. `ovN sym`
is `config/usa/arm9/overlays/ovN/symbols.txt`. Overlay symbols are valid
only while `gLoadedOverlayId` 0x0211c114 (symbols.txt:6598) holds that
overlay (OverlaySlots.c:15, :25). Bss pointers in an overlay are freed
without being cleared (TitleOverlayRuntime.c:780, ov009/SaveMenuRuntime.c:493).
Keys and touch flags: shop.md header; X 0x400 comes from the 0x027fffa8 word
(Pad.c:40). Rows marked "tool" come from `tools/ffta2dsl.py dump`,
`ffta2efx.py info` or `ffta2text.py dump` on baserom.nds, not from code.
Nothing here was checked at run time.

## Screens: what is where

Engine A goes to the lower (touch) screen: POWCNT bit 15 is cleared at
init (Graphics_InitDisplayState.c:12), and the port reads it the same way
(port/runtime/gpu2d.c:69-72). The only other writers are DualScreen3DRuntime
and ov004 (auction). None of them is called by ov002/ov009/ov010/ov012/ov015
(grep). All touch rects in these scenes are in engine-A UiObj coordinates,
which is consistent with that. Per-scene screen order was not checked at run time.

| sub-state | engine A (lower) | engine B (upper) | view strategy |
|---|---|---|---|
| boot (scene 0, 1) | layout 0 (Setup_SequenceStep.c:48); draws nothing of its own | not established | blank or pass-through |
| logos (scene 9, flag 0) | 3D: EFX sequences 2 and 4 from `c_all_title.efx` | 2D BG0 + BG2 title art, uploaded by Title_Initialize before the effects run | lift B BG0+BG2; 3D through the UI draw scope |
| title menu | 3D (BG0 = 3D, `Graphics_ConfigureDisplayLayout(5)`): DSL `title` windows plus the EFX loop (sequence 1) | 2D sub layout 5: BG0, BG2 from nc.pak | redraw the menu natively; lift B BG0+BG2 (`lift_layers(c, f, 1, ..., LIFT_BG0\|LIFT_BG2)`) |
| name entry | 3D UiObj DSL `name` (UiImage_DrawQuad.c:51-53, :117-135) | not established; ov012 makes no Bg_/GX call | redraw natively |
| save/load | 3D (`Graphics_ConfigureDisplayLayout(4)`, ov009/SaveMenuRuntime.c:378): DSL `Data` windows plus Obj framed windows | sub BG and OBJ VRAM cleared (`MenuGraphics_ResetSubDisplay`, MenuGraphics_ResetSubDisplay.c:14-25) | redraw natively |
| credits | 3D: two UiTexture quads (layout 6, ov015/StaffRollWindowRuntime.c:58, :230-238) | sub layout 3 (Graphics_ConfigureDisplayLayout.c:147-148); content not traced | redraw natively (texture plus alpha) |
| scene 3 "menu" | the party scene before or after ov011 loads | | pass-through (section 1) |

Evidence:
- Layout 5: `GX_SetGraphicsMode(1, 0, 1)` puts 3D on BG0 (Graphics_ConfigureDisplayLayout.c:109-124). Sub layout 5 (:145-146, again at TitleOverlayRuntime.c:648) shows all four BGs, with priorities BG3 0, BG2 1, BG1 2, BG0 3 (GraphicsHeapSubBgCharacterRuntime.c:258-260).
- 3D UI belongs to the BATTLE_UI draw scope (port/runtime/battle_wide.h:4-7). 2D lift: port/ui/lift.h.

## RAM anchors

| name | address / path | type | evidence |
|---|---|---|---|
| SCENE | `gCurrentSceneId` 0x02126160 (symbols.txt:7725); `gRequestedSceneId` 0x0212615e (bit 15 = change pending), `gSceneSubmode` 0x0212615c | u16 | SceneTaskTable.c:64, :73-84, :134-140 |
| scene tasks | 0 noop, 1 Setup (ov002), 3 party (ov011), 7 post-intro (ov012), 8 SaveMenu (ov009), 9 Title (ov010), 10 StaffRoll (ov015) | | SceneTaskTable.c:114-124; overlay ids: Setup_RunScene.c:15, SaveMenu_RunScene.c:19, TitleInitialScene.c:48, StaffRollSceneExit.c:15, Setup_RunPostInitialEventSceneTask.c:14 |
| SKIPFX | `gTitleInitialEffectsSkipped` 0x02132e50 (symbols.txt:8381): +0 skip (port `TITLE_READY`), +1 difficulty pick | s8 | TitleInitialScene.c:3-21 |
| TITLE | `gTitle` 0x021357a0 (ov010 sym:22) -> 0x144 bytes, heap 6 | ptr | TitleOverlayRuntime.c:5-27, :624 |
| NAME | `gNameEntryWindow` 0x021375c8 (ov012 sym:125) -> root NameEntryWindow 0x204 | ptr | ov012/NameEntryWindowRuntime.c:5, :60, :233; include/name_entry.h:263-313 |
| SAVE | `gSaveMenu` 0x02134e6c (ov009 sym:31) -> 0x264 bytes, heap 6 | ptr | ov009/SaveMenuRuntime.c:367-368 |
| SMODE | `gSaveMenuMode` 0x021325e7 (symbols.txt:8330): 0 load, 1 save, 2 completion save, 3 title choice 3 | s8 | TitleInitialScene.c:61, :76; ov009/SaveMenuRuntime.c:371-374; ov009/SaveMenuScene.c:226-234 |
| SSTAT | `gSaveMenuOperationStatus` 0x021325e6: 0 entry/saved, 1 corrupt directory shown, 2 loaded, 3 cancelled | s8 | ov009/SaveMenuScene.c:194, :213; ov009/SaveMenuRuntime.c:597, :772, :934 |
| SROLL | `gStaffRoll` 0x02133680 (ov015 sym:12): +0 sound player, +4 back texture, +8 first page texture, +0xc window UiObj | | ov015/StaffRollWindowRuntime.c:8-15, :253 |
| SROLLRET | `gStaffRollReturnToTitleStorage` 0x02132fa4: 0 -> scene 8, else scene 9 | u32 | StaffRollSceneExit.c:20-22 |
| PARTY | `gPartyMenu` 0x02143ca0 (ov011 sym:251) | ptr | port/ui/scene.c:93-94 |
| UiObj | +0 handler, +0x1c/+0x1e x, y (s16), +0x24 element storage, +0x78 bit 2 visible | | include/ui_object.h:59-100; UiObj_SetVisible.c:19-26 |
| Obj windows, TextObjects | `gObjManager` 0x021299e8, `gTextObjectLists` 0x021299d0 | | windows.md sections 0-1 |

### TITLE fields (TitleOverlayRuntime.c:5-25)

| off | field | evidence |
|---|---|---|
| +0x00..+0x14 | 6 task handles | :652-657 |
| +0x18 | `title` DSL resource | :664 |
| +0x1c / +0x20 / +0x24 / +0x28 / +0x2c | UiObj: image group (layout 0), menu (1), image control (2), binary choice (3), language (4) | :702-706, :53, :98, :401, :242, :323 |
| +0x30, +0x54, +0x78, +0x9c, +0xc4 | nc.pak load states: palette 0x4a; characters 0x4b (BG0), 0x4c (BG2); tilemaps 0x4d (BG0), 0x4e (BG2) | :688-698 |
| +0xec | menuSelectionIndex 0..4 (6 = idle timeout) | :991, :1214 |
| +0xf0 / +0xf4 | binaryChoiceIndex 0..1 / languageChoiceIndex 0..2 | :1068, :1154 |
| +0xf8 / +0xfc / +0x100 | row 2 / row 1 / row 3 available (1) | :628-637, :993-1001 |
| +0x104 / +0x108 | image group / menu opacity 0..31 | :917-941 |
| +0x10c | sound player (MIDI 1) | :700 |
| +0x140 | timeoutCounter, saturates at 0x1824 | :817-823 |

Every menu, binary and language window has a HitRectSet at UiObj +0x7c (:101-111, :948).

### SAVE fields (ov009 report; SaveMenuRuntime.c and SaveMenuScene.c)

| off | field | evidence |
|---|---|---|
| +0x04 | window UiObj; handler `SaveMenu_HandleWindowMessage` 0x0213350c (ov009 sym:3); +0x7c UiList; +0x80 HitRectSet of the slot rows | SaveMenuRuntime.c:231-235, :411, :507-510 |
| +0x1c | rowDisplayEnabled; rows draw nothing until it is 1 | SaveMenuRuntime.c:77-79; SaveMenuScene.c:141, :152, :186 |
| +0x20 | selectedSlotIndex 0..1, written every frame in slot select | SaveMenuRuntime.c:544, :585 |
| +0x2c | operationInProgress: 1 while saving or loading | SaveMenuRuntime.c:737, :767, :893, :930 |
| +0x34 | directory blocks [2] x 0xdc (card copy) | SaveMenuScene.c:129 |
| +0x1ec + 0x28*s, s < 2 | slot record: +0 summaryPresent u32, then a 0x24-byte summary | SaveMenuScene.c:92-103, :158-174 |

Summary record (SaveMenu_BuildSlotSummary.c:17-32):

| off | content |
|---|---|
| +0x00 | units in the roster (`UnitRoster_CountUnits`) |
| +0x04 | flagged entry count (meaning not established) |
| +0x08 | 10 glyph bytes of the metadata name at +0x2c, the name-entry mode-0 (character) name (save_data.h:82; ov012/NameEntryInputRuntime.c:373-411) |
| +0x1c | u16: low byte = byte variable 4, difficulty (0 first choice, 1 second choice); bit 15 = flag 0xe (game completed) |
| +0x1e | scene to resume on load |
| +0x1f | level of the template-1 unit (`UnitRoster_GetSaveSummaryGrowthStage`) |
| +0x20 / +0x22 / +0x23 | play time: hours u16 / minutes / seconds |

The slots hold no clan name, location, date, gil, job or face. Gate a SAVE
read on all of: SCENE == 8, overlay 9 loaded, SAVE != 0, SAVE+4 != 0, and
handler == 0x0213350c.

## 1. Sub-states

| sub-state | RAM condition | evidence |
|---|---|---|
| boot | SCENE == 0: `Scene_NoopTask`; the id is 0 until `Scene_UpdateTask` state 1 sets it | Scene_NoopTask.c:3-5; SceneTaskTable.c:49-64 |
| boot setup ("loading" in scene.c) | SCENE == 1, overlay 2; task+8 1..6 = resource init, then initial event script entry 1 (state 5), then scene 9 | ov002/Setup_SequenceStep.c:41-104; Setup_StartInitialEventScript.c:10-17; Setup_RunScene.c:17-20 |
| scene change pending | REQUESTED != 0xffff with bit 15 set (port: LOADING for unknown scenes) | SceneTaskTable.c:73-84 |
| title init / logos | SCENE == 9, SKIPFX+0 == 0. After a soft reset the logos are skipped (0x027ffc20 != 0 is the reset count) | TitleOverlayRuntime.c:892-912; SoftResetControl.c:64 |
| backup error (title) | terminal Obj window 0x90a7 / 0x90ab; pad and touch disabled; never returns | TitleOverlayRuntime.c:902-905; SaveMenu_ShowTerminalMessage.c:9-16 |
| title intro | SKIPFX == 1, overlay 10, TITLE+0x104 rising 0..31 (effect 3, then fade-in of the image group) | TitleOverlayRuntime.c:916-929 |
| title menu | menu UiObj (TITLE+0x20) +0x78 bit 2 set, binary and language windows hidden; input once +0x108 == 31 | :931-944, :1009-1010 |
| new-game difficulty (two choices) | binary window (TITLE+0x28) visible; TITLE+0xf0 = cursor | :1006-1012, :265-297 |
| Second-difficulty notice | after the second difficulty choice is confirmed: framed Obj window 0xcba5 | :1255-1268 |
| language pick | language window (TITLE+0x2c) visible; TITLE+0xf4 = cursor | :1092-1098 |
| Quick-save prompt | row 2 confirmed: framed choice window 0xcb90 (two choices) | :1270-1283 |
| title exit | fade out, all windows hidden; scene request follows | :1196-1212; TitleInitialScene.c:52-92 |
| after title, before the next scene | SCENE still 9, overlay unloaded (TITLE stale): new game loads in `Setup_RunInitialEventSequence`; port reports TITLE, so gate on overlay 10 | TitleInitialScene.c:49-54 |
| name entry (any scene) | overlay 12 and NAME != 0. NAME+0x84: 0 loading, 1 opening, 2 input, 3 confirm prompt (NAME+0x1f8 != 0), 4 closing. In state 2, NAME+0x88 = focus: 0 keyboard, 1 layout selector, 2 actions, 3 text slots | ov012/NameEntryWindowRuntime.c:71, :85, :118; NameEntryInputRuntime.c:708-712, :818; include/name_entry.h:57-68 |
| save/load: intro / summaries loading | SAVE+0x1c == 0 | SaveMenuScene.c:214-222 |
| save/load: slot select | SAVE+0x1c == 1, SAVE+0x2c == 0, no Obj window open, SAVE+4+0x80 registered in `gHitRectRegistry` 0x02131178 (window messages 4/5 also toggle it) | SaveMenuRuntime.c:284-289, :534-604 |
| save/load: confirm load / overwrite | kind-1 choice window: 0xcb88 (modes 0, 3) / 0xcb85 (modes 1, 2, slot occupied) | SaveMenuRuntime.c:716, :889; ov009/SaveMenu_RewriteSlotWithFlags.c:114 |
| save/load: working | SAVE+0x2c == 1; progress window 0xcb84 (new slot), 0x90a5 (overwrite), 0xcb89 (loading) | SaveMenuRuntime.c:737-767, :893-930 |
| save/load: result | 0xcb86 saved (back to slot select), 0xcb8a loaded (SSTAT 2, exit), 0xcb83 slot corrupt, 0xcb8f directory corrupt (SSTAT 1), 0x90a7/0x90ab terminal | SaveMenuRuntime.c:620-625, :770, :797, :932; SaveMenuScene.c:238-250 |
| Completion save (mode 2) | intro 0xcb94; cancel prompt 0xcb95 (two choices) | SaveMenu_RewriteSlotWithFlags.c:88, :93 |
| credits | SCENE == 10, overlay 15, SROLL+0xc != 0; window phase (below) | ov015/StaffRollWindowRuntime.c:52-104, :258-266 |
| scene-3 "menu" | SCENE == 3 and PARTY not valid: the party scene before ov011 is loaded (phase 0 -> `Overlay_LoadById(11)`) or after it leaves. Not a system menu. The in-scene save-and-exit menu runs as scene task slot 18 inside other scenes (battle.md, Config scene menu) | PartyMenuSceneTasks.c:41-60; port/ui/scene.c:92-94 |

Not part of the shell, though reached from it:
- The attract demo after the title times out (menu index 6 -> `EventScript_QueueSceneEntry(0xc)`) is an event scene (TitleInitialScene.c:87-88).
- CharaMake, the three-question intro after New Game, is scene 7 = story family (port/ui/scene.c:103). Its state is `gCharaMakeState` 0x021375c0 (ov012 sym:123; include/chara_make.h:87-117).

## 2. Elements

### Title (DSL `title`, textures `title`, `title_2`; all images are 3D quads)

| element | drawn by | data | native read |
|---|---|---|---|
| full-screen backdrop image (layout 0: one 256x192 image, `title` rect 0, tool) | Title_HandleImageGroupWindowMessage, :44-69 | opacity TITLE+0x104 | texture `title` (dst) |
| 5 menu rows: groups 0x00, 0x0a, 0x13, 0x1c, 0x3d | Title_HandleMenuWindowMessage, :86-221; ids in TitleMenuChoiceElementIds.c:4-6 | row 0: 1 normal / 3 selected. Rows 1-3: normal / disabled / selected / selected-disabled = 0x0b/0x11/0x0d/0x29, 0x14/0x1a/0x16/0x2d, 0x1d/0x23/0x1f/0x31. Row 4: 0x3e / 0x40 | cursor TITLE+0xec; disabled = availability flag 0 |
| row labels and cursor | layout 1 images, `title_2` rects 0-11 (labels by state), 19 (bar), 12 (cursor, wave 2), 28-30 (row 4) (tool) | | the wording is art; which row does what is in section 4 |
| bottom strip | layout 2, one 256x16 image at y 179, `title_2` rect 13 (tool); :392-418 | opacity +0x108 | texture |
| difficulty window | :230-303, layout 3 | rows 0/7: element 1 or 3 and 8 or 10 by TITLE+0xf0; header element 0x0f (`title_2` rect 14, tool) | TITLE+0xf0 |
| language window | :311-382, layout 4 | rows 0, 0x1a, 0x27 by TITLE+0xf4; group 0x0d hidden (:328-329) | TITLE+0xf4; choice -> `Language_SetResourceIndex` 0/2/3 (:551-564) |
| effects | `Title_StartEffectSequenceAndWait(handle, 1, ...)` with handles 2, 4 (logos), 3 (intro), 1 (loop, countdown 0x63) | :800-814, :907-930 | `c_all_title.efx` (efx.md kind 7) |
| upper-screen art | sub BG0/BG2 | nc.pak 0x4a-0x4e | lift |

### Name entry (DSL `name`, texture `name`; ov012 report)

Children are reached through NAME+0x1dc..+0x1f4: layout0, modeText, keyboard, layout10, selector, actions, slots (NameEntryWindowRuntime.c:88-94).

| element | drawn by | data | native read |
|---|---|---|---|
| title line | ModeText window, layout 9 | 9125 (character prompt) / 9126 (clan prompt) by NAME+0x85 (0 character, 1 clan) | NAME+0x85 |
| keyboard grid 6x10 | keyboard window (+0x1e4), layout 0xb, cell 0xc | glyph = message (base[layout][0] + row*cols + col); bases 19000 / 20000 / 21000 for layouts 0 / 1 / 2 (NAME+0x86); a message is {glyph, 0}; blank = 0x01 | kb +0x87/+0x88 rows/cols, +0x8c/+0x90 focus; NameEntryKeyboardRuntime.c:31, :279-286; CharaMakeRuntime.c:412-414 |
| layout selector (3 tabs) | +0x1ec, layout 0xd | +0x85 selected, +0x88 focused | NameEntry_UpdateLayoutSelectorVisuals.c:18-25 |
| Delete / OK buttons | +0x1f0, layout 0xe | +0x88 focused (0 Delete, 1 OK); OK disabled when NAME+0x8c bit 1 == 0 (all slots blank) | NameEntryInputRuntime.c:22-45, :719-722 |
| entered name, 9 slots, cursor | +0x1f4, layout 0xf | +0x90 u16[9] {glyph, 0}, +0x87 cursor 0..8 | NameEntryInputRuntime.c:254-278, :534-545 |
| confirm prompt | framed Obj window | 37058 (character confirm, substitution 0) / 37059 (clan confirm, substitution 1), Yes / Back | NameEntryInputRuntime.c:682-713; windows.md section 1 |
| result | written before the prompt: mode 0 -> `gMainSaveBlock`+0x2c, mode 1 -> +0x18, u8[0x14] | | NameEntryInputRuntime.c:373-411, :748-749; save_data.h:79-84 |

### Save/load (DSL `Data`, layout 0; ov009 report)

| element | drawn by | data |
|---|---|---|
| header text | SaveMenuRuntime.c:266-278 | 0xcb8d (load header, modes 0, 3) / 0xcb8e (save header, modes 1, 2) |
| backgrounds (colour set by mode) | :203-228, :271 | load modes use colours 0x33-0x35 |
| slot rows (2) | `SaveMenu_UpdateSlotRow`, :64-198, list 2x1, cell 236x70 | frames 0x00/0x16 (occupied), 0x2c/0x38 (empty) normal/selected; 0x5b empty-slot text 0xcb8c; 0x44 slot + 1; 0x46 level; 0x5a name; 0x49/0x4d/0x50 h/m/s; 0x53 units; 0x56 entry count; 0x78 completion badge; 0x7a/0x7b difficulty badges |
| Cancel touch button | text panel 1, message 0x23de (glyph only, windows.md) | :282 |
| prompts and results | kind-1 framed windows, centred, y 0x40 | SaveMenuScene.c:54-85 |

Native read: SAVE+0x1ec records (never the card) and SAVE+0x20 cursor. The
row drawer rewrites the cached name bytes (SaveMenuRuntime.c:168-178), so
sanitize the same way: glyphs at or above the encoded-glyph limit show as glyph 2.

### Credits (ov015)

| element | drawn by | data | native read |
|---|---|---|---|
| back plate | `UiTexture_DrawIndexedRect(back, 0, ...)`, polygon id 0x1c | texture `sroll_back` | StaffRollWindowRuntime.c:23, :233 |
| page | `UiTexture_DrawFullTexture(page, ..., alpha)`, polygon id 0x1d | `sroll_%03d`; alpha = window+0x90 (0..31) | :205-207, :236 |

Window fields (StaffRollWindowRuntime.c:106-119):
- +0x7c back texture, +0x80 page texture (cache entry; name at +0x1c, windows.md section 3), +0x84 frame counter, +0x88 hold, +0x8c countdown.
- +0x90 alpha, +0x91 phase: 0 wait, 1 fade in, 2 hold, 3 fade out, 4/5 load the next page, 6/7 end.
- +0x92 page index, +0x93 last page.

The timing table is in frames (:124-131). The window is 256x192 at 0,0 (:155).

## 3. Text

Message id = group*1000 + index (shop.md section 3). Read loaded groups or
the pak; never `Msg_GetString` (shop.md). Texts below are US (tool).

| id | group/index | use |
|---|---|---|
| 0xcba5 | 52/133 | second-difficulty notice |
| 0xcb90 | 52/112 | quick-save load confirm (two choices) |
| 0x90a7, 0x90ab | 37/31, 37/35 | save-data access error (terminal) |
| 9125, 9126 | 9/125, 9/126 | name-entry title line |
| 19000+, 20000+, 21000+ | 19, 20, 21 | keyboard glyphs per layout (22, 23 = unused variant 1) |
| 37058, 37059 | 37/58, 37/59 | name confirm prompts |
| 0xcb83..0xcb95, 0x90a5 | 52/99..117, 37/29 | save/load lines (section 1) |
| 1, 0x32e8 | substitutions 0/1 | default character names (MsgGroupEventMessageRuntime.c:580-620) |

Name entry loads groups 9, 37 and 19-23 (NameEntryWindowRuntime.c:10-16).
Scene 8 loads 37, 6 and 52 (Scene_InitializeUiResources.c:70-71 (case 8)). Which
code loads 52/37 for the title was not traced.

## 4. Art sources

| art | source | evidence |
|---|---|---|
| title layouts | `menu/dsl_bin/<lang>/title_dsl.bin`; textures `title`, `title_2` (tool) plus win_sys_1, win_title, win_misk | TitleOverlayRuntime.c:658-667, :1306-1310; dsl.md |
| title upper screen | `menu/nc_rom/<lang>/nc.pak` 0x4a palette, 0x4b/0x4d BG0 chars/map, 0x4c/0x4e BG2 | TitleOverlayRuntime.c:688-698; sprites.md "Menu graphics resources" |
| title effects | `effect/common/c_all_title.efx` (pc.bin 393.0 by path hash, a candidate): 10 textures (3D), 1 OAM sprite (2 KiB), 1 colour transfer (tool). Which sequence uses which element, and the OAM engine, not established | EfxCommon_InitForScene.c:69-74; efx.md |
| name entry | `menu/dsl_bin/<lang>/name_dsl.bin`, texture `name` | NameEntryWindowRuntime.c:9; dsl.md |
| save/load | `Data_dsl.bin` (textures Save_Load, com_figure) plus win_sys_1, win_misk, com_figure, win_title, com_signal | SaveMenuRuntime.c:386-398, :952 |
| credits | `menu/dst_bin/sroll_back_dst.bin`, `sroll_%03d_dst.bin` (UI texture layout) | StaffRollWindowRuntime.c:270-273; sprites.md "UI textures by name" |

## 5. Actions (inject as DS input)

| sub-state | input | effect | evidence |
|---|---|---|---|
| logos, intro, credits, boot | none | no Pad/Touch reads (ov015 has none; Title_Main reads input only in its menu loops) | StaffRollWindowRuntime.c; TitleOverlayRuntime.c:944-1195 |
| title menu | Up / Down | cursor -1 / +1, wraps 0..4 | TitleOverlayRuntime.c:976-990 |
| title menu | A | row 0 -> difficulty window; row 4 -> language window; rows 1-3 -> confirm; a disabled row plays sound 0xa | :1002-1184 |
| title menu | press on row rect (menu +0x7c, flag 1) | select; release on the selected row = A | :949-972 |
| title menu | idle | menu index 6 (attract demo) once TITLE+0x140 reaches 0x1824 and 30 idle frames have passed | :1189-1194, :1213-1216 |
| row results | | 0 new game (difficulty -> byte variable 4), 1 SaveMenu mode 0 (load), 2 quick-save load, 3 SaveMenu mode 3 (label not established), 4 language (saved, title restarts) | TitleInitialScene.c:52-89; Setup_RunInitialEventSequence.c:22 |
| difficulty / language | Up / Down, A, B; press (flags 5) selects, release on the row = A, release outside after an outside press = B | B returns to the menu | TitleOverlayRuntime.c:1013-1176 |
| name entry, state 2 | X commit (OK), B delete, L/R previous/next layout; A writes the focused cell (keyboard), Delete or OK (actions); D-pad moves and crosses between groups at the edges | | ov012/NameEntry_ProcessInput.c:79-87; NameEntryInputRuntime.c:97-140, :429-458, :765-776; NameEntryKeyboardRuntime.c:96-130 |
| name entry, state 2 | new touch (flag 4): NAME+0x98 rects 0-2 layout, 3 Delete, 4 OK, 5-13 slot cursor; inside the keyboard rect (kb +0xa4..+0xb0) -> cell = offset / cell size, written at once | | NameEntry_ProcessInput.c:28-74 |
| name confirm | Obj choice window: Yes (0) closes; Back or B returns to state 2 (the name is already saved) | | NameEntryWindowRuntime.c:159-164; NameEntry_PollPendingWindow.c:15-20 |
| save slot select | Up / Down wrap 0..1; A (mode 1 any slot, other modes occupied slots only, else sound 0xa); B cancel (SSTAT 3) | | SaveMenuRuntime.c:575-598 |
| save slot select | press on a slot rect (SAVE+4+0x80) selects; release on the selected slot = A; release on Cancel panel 1 = B | | :549-572 |
| save prompts | `{choices:1}` starts on Cancel (index 1): Up then A to proceed; B cancels; plain messages close on A, B or a touch release | | Obj_RunMessagePromptAndCompareChoice.c:46-48; Obj_ShowMessageAndWaitForClose.c:61-70; windows.md section 1 |

## 6. Write-free getter audit

A native view reads RAM. It does not need to call any of these:

| function | verdict | evidence |
|---|---|---|
| `Title_ShouldPlayInitialEffects`, `SaveMenu_GetMode`, `SaveMenu_GetOperationStatus`, `SaveMenu_GetRememberedSlotIndex` | one load each, no store; read the byte instead | TitleInitialScene.c:8-11; symbols.txt:6057-6062 (0x10-byte bodies) |
| `NameEntry_IsDone`, `NameEntry_GetTextSlotCount`, `NameEntry_GetTextCursorIndex`, `NameEntry_HasNonBlankSlot`, `NameEntry_GetKeyboardMessageId` | write-free (ov012 report); ov012 code, valid only while it is loaded | NameEntryWindowRuntime.c:253-266; NameEntryInputRuntime.c:341-365; NameEntryKeyboardRuntime.c:279-286 |
| `Title_CheckSaveDirectoryAvailability`, `Title_CheckLinkedSavePayloads`, `Title_ProbeSaveAvailability`, `SaveMenu_Read*`, `SaveMenu_ValidateDirectoryBlock`, `SaveMenu_LoadSlot` | NOT write-free: card I/O, locks, sleep toggles, checksum zeroing; may write the card | TitleOverlayRuntime.c:429-533; SaveMenu_ReadBackupBlocking.c:21-42; SaveMenu_ValidateDirectoryBlock.c:25-26; SaveMenuRuntime.c:912-917 |
| `Title_GetLanguageChoiceIndex` | calls `Language_GetResourceIndex` (not audited); read TITLE+0xf4 instead | TitleOverlayRuntime.c:535-549 |
| `NameEntry_PrepareKeyboardCell`, `NameEntry_PrepareTextSlotRow`, `SaveMenu_UpdateSlotRow`, `NameEntry_PollAndReleaseOverlay` | NOT write-free (element visibility, cached bytes, overlay unload) | NameEntryKeyboardRuntime.c:25-36; SaveMenuRuntime.c:172-178; NameEntryOverlayOwnership.c:28-32 |
| `Msg_GetString` | never (FX_ModS32 writes the divider) | shop.md section 3 |

## 7. The one-screen views

`port/ui/read_shell.c` reads every state above from RAM only (gated on
scene, overlay id, pointer range and the handler word);
`port/ui/shell_kit.c` holds the shared drawing (DSL groups, number
groups, boxes rebuilt from their pieces at any size, alpha layers, the
DS's master brightness, side extension, text windows as modals). Each
view also requires `ui_roots_only` with its own handlers (plus
`UiWindow_HandleMessageRequest` 0x020e2588, a prompt's host) and no open
Obj window of a kind textwin does not draw.

| view | claims | design |
|---|---|---|
| title (`view_title.c`) | scene 9 with overlay 10; also scenes 0 and 1 and scene 9 after the overlay is gone, when no UI root is visible | composed across 16:9: on the left (x 48) the upper screen lifted 1:1 above the lower screen's `title` texture, a 256-wide column (the upper's top 24 rows cut) with the lifted logo band, its edges extended to the canvas sides; on the right, centred beside the logo, the menu (availability from TITLE+0xf8..+0x100), difficulty and language rows from the `title` layouts at their opacities (each layout's images placed by their bounding box over all variants, so the cursor does not shift them); the copyright strip at the bottom of the right side; notices and prompts as modals. Clicks step the cursor with Up/Down, then A |
| | logo and intro effects, boot, between scenes | fallback inside the view: the lower DS screen lifted 1:1, centred, on black. The logo band (lower rows 0-87, above every menu row) is always lifted: the logo and its sparkles are effect 3D |
| | second-difficulty notice, quick-save prompt, backup errors (the title faded, its windows hidden) | the game's window as a modal on black. Native art follows the DS fades: master brightness and the colour effect's brightness change (the title's screen fades use BLDCNT/BLDY) |
| name (`view_name.c`) | overlay 12, NAME states 1-4 | one centred panel in the `name` art, over the event's widened 3D room when one is loaded (the clan name) or a dark wash: prompt line, crest, the nine slots with cursor, the three tabs with L/R tags, the 6 x 10 keyboard (cells drawn from message base + index), Delete and Done; hints L/R/A/B/X; the confirmation as a modal. Clicks tap the game's own rectangles (NAME+0x98 HitRectSet, the keyboard list's origin and cell size) |
| save (`view_save.c`) | scene 8, overlay 9, SAVE window handler | the menu's gradient full-bleed (load colours in modes 0 and 3), the header bar widened, the two slots as the game's rows in a centred list, the selected slot's summary beside it; prompts, progress and results as modals. Clicks step the cursor with Down, a click on the selected slot is A |
| credits (`view_credits.c`) | scene 10, overlay 15, the staff roll window | `sroll_back` rect 0 centred, its edges carried to the canvas, the page `sroll_%03d` at the window's ramp; DS fades applied. Verified only on the synthetic fixture |
| title | the classifier's loading state outside scene 1 (port/ui/scene.c `identify`: a scene change requested for a scene without a task; `map_sub`: scene 4 without overlay 3 or its world map) | `shell_transition` (shell_kit.c): the whole canvas in the lower screen's one colour when it is flat, else that screen 1:1 and centred, the canvas around it extended from its edges |
| save | scene 8 without the menu: SAVE not allocated yet (SaveMenuRuntime.c:367), its window not made yet (:411), or the window hidden (+0x78 bit 2 clear) through `SaveMenu_Shutdown` (:447-493) | `shell_transition`, a message the game opens meanwhile as a modal |
| name | NAME state 0 (`name_loading`, read_shell.c: the root's handler, state 0, its children not made until message 3, ov012/NameEntryWindowRuntime.c:60-71, :84-93) | the widened room behind the coming panel when a map is loaded (the clan), else `shell_transition`; no panel, no hints |

### Between scenes (2026-12-01)

What the DS shows in the frames the views above take between scenes, from
DS shots and RAM dumps of the quest movie as onescreen_check.sh runs it
(physical frames; fixture `between`, tools/native/onescreen/fixtures.tsv):

| frames (quest) | RAM | DS | before this round |
|---|---|---|---|
| 1998-2000 | scene 7, overlay 12, NAME state 0, children 0 | both screens black | stock layout (3) |
| 45259-45265 | scene 2, overlay 12, NAME state 0, the pub's room loaded | the room on the lower screen, the event's art on the upper | pass-through (7) |
| 39763-39764, 41049-41050, 48529-48530, 41757 | scene 4, overlay 3, the world map pointer not valid (`map_sub`; WORLD_MAP 0 in dump 39763, not read in the others): entering the map at 39763, 41049, 48529, leaving it at 41757 | both black | stock layout |
| 40636-40637, 41762, 55051-55052 | scene 4, overlay unloaded, the requested-scene word 0x8008 then 0x8, 0x2, 0x8002 (bit 15: change pending) | both black | stock layout |
| 48889, 53540, 53935-53939, 54527 | scene 4 submode 4: 48889 a change to scene 2 requested, overlay unloaded; the others overlay 3 with the world map pointer not valid per `map_sub` (not read from a dump) | upper the clan card, lower black | stock layout |
| 40638-40651 | scene 8, overlay 9, SAVE+4 0 | both black | stock layout (14) |
| 41044-41048 | scene 8, the window hidden, then overlay unloaded with scene 4 requested | both black | stock layout (5) |

The card-up, map-black frames are drawn black: the upper screen there is
the clan card, which the one-screen views show only on clan screens
(spec section 2). Smoke has the same frames up to 40651 (no save exit
before 50000).

### Events over the travel map

Scene 4 frames the classifier calls events (`map_sub`: a script queued,
`gEventScriptState` queue phase 0x0212ef06 non-zero, with the map's
button hidden): in the quest movie 40172-40336, 48613-48792 and
53617-53715 (444 frames; smoke 40172-40336), the map tutorials: the
party's marker on Targ Wood's area and a framed message window (DS shots
40260, 48700).
`view_story.c` keeps the travel view's picture under them: it calls
`view_travel`'s match and build (that file is not changed) with the
sub-state set to the area or the world map by WORLD_MAP+0x839c, as
`map_sub` tells them apart; the travel view draws the map, its status and
the event's windows as modals. Its bottom band (the map's controls;
whether the map reads them while a script runs is not established) is
covered by the row above it, and the
story view's hints (A on a page that waits, the d-pad in a choice) go
there. Clicks advance a waiting page (A), as in other events. When the
travel view declines, the lower screen is the picture (as events without
a map). Not drawn: the party's marker walking on the area (the travel
view does not draw it).

## Gaps

- The physical screen order per shell scene is inferred from the init POWCNT write, not run time. The engine of the EFX OAM sprite is unknown. Engine B content for name entry and credits is unknown.
- Labels of title rows 2-3 (beyond the quick-save prompt text) and the meaning of SaveMenu mode 3 (load, then event scene entry 7, SaveMenuRuntime.c:926-928) are unknown. Row wording is texture art (`title_2`); render with `ffta2dsl.py png` under build/ to read it.
- What scene 1's initial event script (entry 1) shows is unknown.
- Whether overlay bss is zeroed on load is unknown, so gate on the overlay id and the handler word.
- The save summary +0x04 count and SAVE+0x18, +0x24..+0x2b are unknown.
- DSL coordinates quoted above come from the tool. For touch, use the HitRectSets in RAM.
- The save view's first frames (quest 40652) and the name view's opening (state 1, quest 2001) show their panels while the DS is still black; whether the DS fades them in by brightness or by drawing nothing yet is not established.
- Events over the travel map were checked only on the three Targ Wood tutorial runs of the quest movie; what other scene-4 scripts show is not established.
- Events over the travel map: the party's marker is not drawn (the travel view does not draw it); the story view hit-tests the windows where `view_travel.c` lays them out today (its modal area), so a change there moves the travel view's windows without the story view's click areas.

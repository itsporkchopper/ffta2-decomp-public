# Party view: per-sub-state inventory

What a native one-screen Party view needs to redraw the ov011 party menu
from RAM reads and drive it with injected DS input. Same form as shop.md
and battle.md. Files without a directory are `src/ov011/`, and the
`PartyMenu_` prefix is dropped (`ProcessTask.c` = `PartyMenu_ProcessTask.c`).
`main/` = `src/main/`. Main symbols: `config/usa/arm9/symbols.txt`; ov011
symbols: `config/usa/arm9/overlays/ov011/symbols.txt` (valid only while
overlay 11 is loaded: main/PartyMenuSceneTasks.c:59, :88, :103, :109).
Keys and touch flags: shop.md header (X 0x400, Y 0x800: main/Pad.c:40).
Message text was read from `JD_message_0.pak` with `tools/ffta2text.py`.

## RAM anchors

| name | address / path | type | evidence |
|---|---|---|---|
| ENTRY | `gPartyMenuEntryModeAndInitialUnitStorage` 0x0212ee9c (symbols.txt:7998): +0 entryMode u8, +4 initialSelectedUnit | | main/PartyMenuSceneTasks.c:3-7, :162-170 |
| CTX | `gPartyMenu` 0x02143ca0 (ov011 symbols.txt:251), PartyMenuContext 0x624, 0 when absent | ptr | include/party_menu.h:136-235; CreateContext.c:23, FreeContext.c:12-13 |
| CTX+0 | task; task+8 = state (TS below) | ptr | party_menu.h:137; ProcessTask.c:11-13, :141 |
| CTX+0x08 / +0x608 / +0x609 | entries[25] (pointers into entry storage) / entryCount (s8) / selectedEntryIndex | | ImportUnitListState.c:21-28; BuildGroupedUnitEntries.c:64 |
| CTX+0x6c | selectedEntry; entry+0 = Unit* | ptr | SelectUnitEntry.c:20-22; PartyMenu_GetSelectedEntry.c:5-6 |
| CTX+0x74 | extraEntry (mode 1: the constructed recruit, `gMenuConstructedUnit` 0x02143ccc) | ptr | ImportUnitListState.c:22; MenuUnitListRuntime.c:647-655 |
| CTX+0x88..0xc4 | window slots 0-15 (table in section 1) | ptr[16] | party_menu.h:158-177 |
| CTX+0xcc | command menu Obj list window id, -1 none | s32 | party_menu.h:182; ProcessViewRequest.c:52 |
| CTX+0xd0 | action/plain message Obj window id | s32 | ProcessTask.c:255; OpenActionMessageWindow.c:109 |
| CTX+0x5ec / +0x5ee / +0x600 | viewCode (shown) / requestedViewCode / returnViewCode (1 = none) | u16 | party_menu.h:191-201; ProcessTask.c:285-329 |
| CTX+0x5f0 | messageId for task states 25/26; or the chosen choice (0xff cancelled) after state 24 | u16 | ProcessTask.c:255; PollChoiceTaskState.c:13-20 |
| CTX+0x5f2 | help message id shown (0xffff none; ids 0x9858+ are item help) | u16 | ProcessHelpWindowRequest.c:16-24, :52, :62 |
| CTX+0x5f4 | viewArguments[3] | s32 | ProcessViewRequest.c:117-120 |
| CTX+0x60d | requestedUnitType (job being changed to) | u8 | ProcessUnitTypeSelection.c:79 |
| CTX+0x613 / +0x614 | messageStackTop / messageStack[3] (job and dismiss warnings, last pushed shown first) | | OpenActionMessageWindow.c:54-75 |
| CTX+0x620 | flags: bit 0 help shown, 1 view request pending, 4 cancel allowed on roster, 5 command close allowed, 6 unit cycling allowed, 8 inventory empty | u32 | party_menu.h:103-134 |
| list window | slot object 0x220: +0x7c UiList*, +0x88 HitRectSet, +0x1f4 message window id, +0x204 requestArguments[3], +0x212 messageId, +0x218 rowStorage, +0x21c bit 14/15 message pending | | party_menu.h:285-338 |
| ITEMINFO | `gItemInfoState` 0x02132634 (symbols.txt:8335) +0x14 selectedUnit (mirror of CTX+0x6c unit), +4 item id | | main/ItemInfoUnitViewRuntime.c:283-289; shop.md |
| CMP | `gItemInfoStatComparison` 0x021326d4 (symbols.txt:8337): 0 none, 1 equip preview (totals), 2 item bonuses, 3 deltas | s32 | main/ItemInfoUnitViewRuntime.c:404-437, :133-176 |
| CMPSTATS | `gItemInfoComparisonStats` 0x021326d8 (symbols.txt:8338): s16[8] Attack, Defense, Magick, Resistance, Move, Jump, Evasion, Speed | | main/Unit_CalculateEquipmentStats.c:31-38 |
| DETAIL | `gItemInfoDetailPanel` 0x02132bc4 (symbols.txt:8355) +0 detailView (1 equipment, 2 item comparison, 3 item stats, 4 ability set; 0 mid-transition), +8 transitionState | s32 | main/ItemInfo_RequestDetailView.c:3, :25; ItemInfoUnitViewRuntime.c:117-131, :293, :302; ItemInfo_ShowItemComparison.c:8; ItemInfoDetailView.c:571 |
| HISLOT | `gItemInfoHighlightedEquipmentSlot` 0x0211e888 (symbols.txt:7544) | u8 | main/ItemInfoUnitViewRuntime.c:291-298 (agent read) |
| CURSOR | `gMapCursorCoreState` 0x0212f014 (symbols.txt:8023): +0 mode, +3 suspended, +4 enabled, +6/+8 tile x/y | | main/MapCursorCoreState.c:6-14 |
| FACEWIN, text panels, Obj windows, HitRectSet | as battle.md / shop.md / windows.md | | |

Entry record (0x70; storage from heap 7, MenuUnitListRuntime.c:618-621):
+0 Unit*, +4 SpriteInstance (+0x14 bit 0 visible, +0x24/+0x26/+0x28
projected x/y/z, +0x42 alpha), +0x58 animation, +0x5c u16 equipment
snapshot[5], +0x66 changedSlotMask, +0x68/+0x6a R/P snapshot, +0x6c u16
animation id, +0x6e/+0x6f tile x/y (MenuUnitListRuntime.c:185-192, :319-334,
:630-641; include/sprite_instance.h:48-115; FindEntryAtTile.c:15). Scene path
tile of entry i = (i%6, (i/6)*2+2) (MenuUnitListRuntime.c:630-631); battle
path (mode 3) tile = the unit's battle tile (BuildGroupedUnitEntries.c:126-128).
No number field: roster number = unit +0x09, property 7 (RenumberUnitEntries.c:19-21).

Unit fields (include/unit.h:36-77; property ids from main/Unit_GetProperty.c):
+0x06 job (6), +0x07 race (5), +0x09 number (7), +0x0c name message (9),
+0x0e / +0x0f primary / secondary ability group (0xa / 0xb), +0x10 job label
message (0xc), +0x1a level (0xe), +0x1b EXP (0xf), +0x1c speed base,
+0x34/+0x36 HP, +0x38/+0x3a MP (0x1d-0x20), +0x3c..+0x42 base
Atk/Def/Mag/Res, +0x44 equipment u16[5] (0x25), +0x4e R-ability (0x28),
+0x50 P-ability (0x29), +0x52 ability progress u8[0xc8] (bit 7 mastered,
bits 0-6 progress; main/Unit_GetAbilityProgressPointer.c:26). Property 8 bit
0x200 = unit away on a dispatch quest (message 0xcb75, ProcessTask.c:268-272;
PollCommandSelectionWindow.c:133-143).

## 1. Sub-states

Scene path: scene 3 (`PartyMenu_RunSceneTask`), CTX task = `ProcessTask.c`
states (TS). Battle path (mode 3): overlay task `StepUnitMenuOverlay.c`,
same state numbers for 7-21. port/ui/scene.c classifies UI_SUB_PARTY as scene
3 with CTX valid; mode 3/7 (battle overlay) is not scene 3, so scene.c does
not classify it as party (port/ui/scene.c:92-95; battle.md "Party / unit menu").

| entry mode | set by | commands (command menu row id) | evidence |
|---|---|---|---|
| 0 Party (clan menu) | RunSceneTask reset | rows 3, 5, 6, 7, 8 | CreateViewChoiceWindow.c:28-45; PartyMenuSceneTasks.c:49-51, :89 |
| 4 Party from queued mode 10 | main/EventScript_StartQueuedModeScript.c:18 | as 0 without row 8 | CreateViewChoiceWindow.c:28-38 |
| 1 recruit offer | main/EventScript_OpPrepareTemplateUnitMenu.c:8 | rows 10, 2, 4, 11 | CreateViewChoiceWindow.c:46-56 |
| 2 clan full, pick unit to dismiss | ProcessTask.c:366 | rows 12, 2, 4, 11 | CreateViewChoiceWindow.c:57-67 |
| 3 battle unit menu | main/ScriptBuiltin_OpenPartyMenuForUnit.c:21 | rows 2, 4, 9 | CreateViewChoiceWindow.c:68-76 |
| 5 Fitting Room | main/EventScript_StartQueuedModeScript.c:15 | no command menu: view 1 goes straight to view 20 | ProcessViewRequest.c:33-37 |
| 7 battle item list | main/PartyMenuSceneTasks.c:132-133 | banked list view 22 only | StepItemMenuOverlay.c:55 (agent read) |
| 6 | no writer found | | agent grep of relocs |

| sub-state | RAM condition | evidence |
|---|---|---|
| Loading / map pan | TS in {3, 6, 7, 8} | ProcessTask.c:142-180 |
| Roster (3D lineup + unit card) | TS 53; CURSOR mode 5 | ProcessTask.c:407-511 |
| Entry notices (mode 5 0xc35b, mode 1 0xcb93, mastered 0xcb9e) | TS 25/26, CTX+0x5f0 = id | ProcessTask.c:182-199, :254-260 |
| Command menu | TS 11, CTX+0xcc != -1, viewCode 1; choice = window +0x68e | PollCommandSelectionWindow.c:34-188 |
| Dispatched-unit refusal 0xcb75 | TS 12/13 | ProcessTask.c:268-283 |
| A view window open | TS 16 and CTX+0x620 bit 1; CTX+0x5ec = view code | ProcessViewRequest.c:117-125; ProcessTask.c:291-292 |
| Action confirmation (dismiss, hire, turn away, job warning, Fitting Room bill) | TS 24, CTX+0xd0 open; which = CTX+0x5ee | OpenActionMessageWindow.c:41-111; PollChoiceTaskState.c:10-43 |
| List-window message (Optimize, ability loss, validation, revert) | list window +0x21c bit 14 (choice) or 15 (plain), +0x212 message id | party_menu.h:261-264; BeginListMessage.c:19-20 |
| Help window | CTX+0x620 bit 0; CTX+0x5f2 = message | ProcessHelpWindowRequest.c:27-64 |
| Item Info sheet page (L toggles item/unit page in candidate and Fitting Room lists) | DETAIL +0 (values in anchors); ITEMINFO +4 item on item pages | HandleBankedListMessage.c:408-432; HandleEquipmentMessage.c:85 |
| Job change animation | TS 37-46 | ProcessTask.c:537-600 |
| Fitting Room bill animation | TS 47/49 | ProcessTask.c:601-621 |
| Exit | TS 20/57 (scene) | ProcessTask.c:384-398 |

| view | meaning | slot (CTX+) / layout | evidence |
|---|---|---|---|
| 2 / 3 / 20 | equipment slots: view only / equipment change (+ optimize row) / Fitting Room (+ restore-original row) | 0 (+0x88) / hensei 0 | ProcessViewRequest.c:58-61; CreateChildWindows.c:84-98 |
| 14 | candidate list for one slot | 7 (+0xa4) / hensei_item 0x11, tabs 8 (+0xa8) 0x10, help 9 (+0xac) 0x13 | ProcessEquipmentSlotSelection.c:61-73 (agent) |
| 18 / 19 | inventory browser (X) from command menu / roster | 7 | PollCommandSelectionWindow.c:51-66; ProcessTask.c:441-458 |
| 21 | Fitting Room shop list for a slot (ItemMenu equipment list, mode 2 of shop.md) | 14 (+0xc0) | ProcessViewRequest.c:107-112 |
| 13 | item ability preview (abilities taught by an item) | 6 (+0xa0) / hensei 0x10 | ProcessViewRequest.c:62-64 |
| 4 / 5 | ability slots: view / edit | 1 (+0x8c) / hensei 2 | ProcessViewRequest.c:71-74 |
| 15 | abilities of one set (read only) | 11 (+0xb4) / hensei 9 | ProcessViewRequest.c:75-77 |
| 16 | R- or P-ability choice | 13 (+0xbc) / hensei 0x12 | ProcessViewRequest.c:78-80 |
| 17 | secondary A-ability set choice | 12 (+0xb8) / hensei 0x12 | ProcessViewRequest.c:81-83 |
| 6 | job list | 5 (+0x9c) / hensei 0xb | ProcessViewRequest.c:87-89 |
| 9 | status view (mode 3): status effects | 2 (+0x90) / hensei 0xe | ProcessViewRequest.c:84-86 |
| 7 | unit sort | 4 (+0x98), 0x5a4 | ProcessViewRequest.c:100-105 |
| 8 / 10 / 12 | Dismiss / Hire / Dismiss (mode 2) execution | 3 (+0x94), +0x92 phase | ProcessViewRequest.c:90-99; HandleUnitRecordActionMessage.c:66-252 |

Screens: the lineup is the 3D map with sprite instances; the unit card is
`bt_status` drawn as 3D quads on the main engine
(main/UiTexture_DrawTexturedQuad.c:17, :72-78); the unit sheet (ItemInfo) is
the sub engine (SubOam, `GXS_LoadBG2Scr`; main/ItemInfoUnitViewRuntime.c:104-108,
:182). The list windows' engine and the physical screen order in this scene
are not established.

## 2. Elements

### Roster (TS 53)

| element | drawn by | data | native |
|---|---|---|---|
| unit sprites on the lineup | MenuUnitListRuntime.c:319-342 | unit sprite set `Unit_GetDataProperty(unit, 0x53)`, palette 0x57; pose = entry +0x6c (0, 1, or 0x19 looping pose for a unit with a new ability); dispatched units tinted 0x318c | UnitSst/UnitCg (sprites.md "Unit sprite sets"), not atl.pak |
| sprite screen position | sprite instance | entry +0x24/+0x26 minus map view (gMapControl +0x20/+0x22) | main/Map_GetViewPosition.c:8-9; HandleUnitEntryOverlayMessage.c:50-52 |
| world position | MenuUnitListRuntime.c:386-393 | (tileX*32+16, height<<4, tileY*32+16) | plain read |
| dispatched marker | HandleUnitEntryOverlayMessage.c:40-58 | rect 0x24 of texture `Hensei_4bit` over entries with property 8 bit 0x200 | flag read |
| platforms | map resource 0x1772 (MenuUnitListRuntime.c:781-797) | not established whether map geometry | |
| map cursor | MapCursor | CURSOR +6/+8 tile; tap rect = cursor screen position (`MapCursor_GetScreenPosition`) x-16..x+16, y-8..y+8 | ProcessTask.c:419-432 |
| unit card: name, level, HP cur/max, MP cur/max, state icon, face | FACEWIN window 0 via `UiWindow_TryShowUnitMessageWindow(0, unit, {align 2})` | battle.md "Unit face windows"; name = property 9; face.pak entry `Unit_GetFaceTextureId` | PartyMenu_TryShowUnitMessageWindow.c:13-17; main/UiWindowUnitFaceText.c:177-254 |
| footer panel 0x23 (inventory-browser button; dim when inventory empty) | UpdateTextPanel.c:8-15 | 0x23bf | text panel table |
| footer panel 0x26 (back button) | ShowMessagePanel.c:6-11 | 0x23df (shown as `{icon:5}` alone, windows.md section 4) | |

### Unit sheet (ItemInfo, sub engine; follows CTX+0x6c via `ItemInfo_SetUnit`)

| element | drawn by (main/) | data | native |
|---|---|---|---|
| roster number, race icon | ItemInfoUnitViewRuntime.c:105-108 | property 7; race property 5 -> sprite list 0x1d + icon index | plain read |
| level, EXP + bar | :109-114 | property 0xe, 0xf; bar x = exp*0x45/99 + 0x3b | plain read |
| property 0x10 (MVP value) | :115-116 | tilemap digits | plain read |
| Move, Jump, Evasion, Speed, Attack, Defense, Magick, Resistance | :133-143 | `Unit_CalculateEquipmentStats(out, unit, 0)` out[4,5,6,7,0,1,2,3] | call (write-free, below) |
| stat deltas | :144-155 | CMP 1: CMPSTATS[i] - current; CMP 3: CMPSTATS[i] as delta | plain read + recompute |
| item bonuses (detail view 3 / CMP 2) | :117-131, :159-176 | ItemData record of ITEMINFO+4 | table read |
| ability-learning bar | :177-180 | `Unit_SummarizeAbilityGroupLearning` (allocates heap 8: main/Unit_SummarizeAbilityGroupLearning.c:47) | not write-free: recompute from +0x52 |
| name, job label | ItemInfoUnitLabelSprites.c:103-111 | property 9, property 0xc | message table |
| HP, MP numbers and bars | ItemInfoUnitLabelSprites.c:240-254 | unit +0x34..+0x3a | plain read |
| detail view 1: equipment | ItemInfoAbilityDetailContent.c:102-113 | 5 names 0x2af8+id, icons | plain read + shop.md icons |
| detail view 1: ability sets, R/P | ItemInfoAbilityDetailContent.c:115-126 | 0x7d0+group, 0xbb8+ability | plain read |
| graphics | ItemInfoDetailView.c:304-354 | nc.pak 0x25-0x28, 0x2a, 0x2b, 0x40 | ROM |

### Command menu (TS 11; Obj list window kind 2, id CTX+0xcc)

Rows = ObjListWindowRowData at CTX+0xd4 (+0x408 rowItemIds = view codes),
cursor window +0x68e (battle.md command menu; windows.md section 2). Texts
in the mode table above (0x237c-0x2383, 0x23b5-0x23b6). Disabled
(UpdateChoiceAvailability.c:18-93): rows 3/5/6 when property 8 bit 0x200
(modes 0, 4); row 8 when property 4 != 0 (mode 0); row 11 when
property 4 != 0 (mode 1); mode 2: row 12 disabled on the extra entry,
row 11 enabled only there. Help line: CTX+0x5f2 (view 1 key =
property 0xd, ResolveHelpContentKey.c:20-22).

### Equip: slot list (views 2/3/20, slot 0)

rowStorage = 6 rows x 0x94 (PrepareEquipmentComparisonList.c:59;
BuildEquipmentSlotRows.c:22-33): +0x00 icon texels 0x80, +0x80 palette
index, +0x88 label text, +0x8c item id, +0x8e help code (0x17+i, row 5 0x1c),
+0x90 bit 0 dimmed. Selected row = UiList columnCount*(scrollRow+cursorRow)
+ scrollColumn + cursorColumn (include/ui_list.h:26-31).

| element | drawn by | data | native |
|---|---|---|---|
| rows 0-4: item name | UpdateEquipmentSlotRow.c:50-100, element 5 | unit +0x44[i]; 0x2af8+id; colour 0x2a when entry +0x66 bit i (Fitting Room change) | plain read |
| rows 0-4: icon | element 7, hidden when id 0 | shop.md section 4 | ROM |
| slot captions | none: cell layout 4 has text 5, image 6 (Hensei_4bit rect 7, same for every row) and icon 7; title image layout 0 element 0xd (Hensei_4bit rect 23) | `ffta2dsl.py dump baserom.nds hensei 4` | DSL |
| row 5 | views 3 / 20 only | 0x23d5 (optimize label) / 0x23c6 (restore-original label) (dim until a change) | BuildEquipmentSlotRows.c:62-103 |
| panel 0x20 (help button), panel 0x22 (remove-equipment button) (views 3/20; bright when id != 0) | ShowSharedMessagePanelIfNeeded.c:10; ShowMessagePanelForView.c:5-9 | 0x233b, 0x23c0 | |
| sheet: highlighted slot, equipment page | ItemInfo_ShowEquipment / SetComparisonItem | HISLOT; DETAIL | plain read |
| help | ResolveHelpContentKey.c:26-37 | item help 0x9858+id; row 5: 0xcb9f (view 3), 0xc360 | message table |

### Equip: candidate list (views 14/18/19/22, slots 7-9)

State block at slot 7 +0x218 (0x510c; PrepareBankedItemListWindow.c:82):
+0 active bank (s8), +1 bank count 8, +2 equipment slot, +3 mode (0 equip,
1 Item List, 2 battle items), +8 banks[8] x 0x998: rows[0x90] x 0x10
{SaveInventoryEntry*, name text, check flags, bit 0 allowed / bit 1 reorder
mark}, +0x900 rowOrder[0x90], +0x990 rowCount, +0x994 first visible, +0x996
selected; +0x4cc8 icon slots[8] x 0x88 (BuildBankedItemRows.c:4-9, :110-115;
UpdateVisibleBankItemIcons.c:15-70). Selected row = banks[a].rows[rowOrder[i]]
(UpdateBankedItemSelectionPreview.c:90). Bank = `ItemMenu_GetItemCategory`
(main/ItemMenu_GetItemCategory.c:8-27; bank 7 consumables skipped in mode 0).

| element | drawn by | data | native |
|---|---|---|---|
| tabs (8, active/inactive element pairs 8/9 .. 0x1d/0x1e), empty banks collapsed | LayoutBankTabs.c; InitializeBankTabsPanel.c:40-76; LayoutBankTabs.c:74-115 | label 0x4656+bank | plain read |
| row: name (dim when not allowed), equipped count, owned count, icon | UpdateBankedItemRow.c:59-89 | inventory entry +2 / +3 (save_data.h:103-107) | plain read |
| help box | UpdateBankedItemHelp.c:18-38 | shop.md description box | message table |
| stat preview (mode 0) | PreviewEquipmentSelection.c:38-60 | CMP = 1, CMPSTATS = totals with the slot replaced; unit record untouched | plain read; or `Unit_CalculateEquipmentStats(out, unit, ids5)` |
| panels 0x24 cancel / ability-info buttons, 0x49 item-info button | ShowListMessagePanel.c:8-18; ShowBankedItemMessagePanel.c:7-12 | 0x23de / 0x23d6, 0x23c3 | |

Validation messages when A hits a disallowed row
(SelectItemValidationMessageId.c:3-36, flags from main/Unit_CheckEquipment*):
0xcb20-0xcb25 hands/location, 0xcb2b job cannot equip, 0xcb2c no spare copy,
0xcb2e second hand, 0xcba2 P-ability, 0xcb2d default; 0xcb73 capacity 99
(view 21). Ability-loss confirm 0xcb2a (ProcessBankedItemSelection.c:132-139).

### Jobs (view 6, slot 5)

rowStorage = 16 x 0x10 (InitializeUnitTypeListWindow.c:17-18;
BuildUnitTypeRows.c:5-25): +0 name text, +4 unitType, +6 help id, +8/+9/+0xa
Move/Jump/Evasion delta, +0xc bits: 0-7 mastery %, 8 mastered, 9
selectable, 10 current, 11 bar on, 12 prerequisites still met after change,
13 equipment lost, 14 hidden (placeholder name 0x23c2), 17 reset option.

| element | drawn by | data | native |
|---|---|---|---|
| job name | UpdateUnitTypeRow.c:38-52, element 5 | 0x3e8 + type; current job colour 0x2a; dim when bit 9 clear (locked jobs greyed, not hidden) | message table |
| mastery bar / mastered mark | elements 7 / 0xc | bits 0-8 | plain read |
| list shape | UiList_ConfigureGrid (BuildUnitTypeRows.c:213) | layout 0xb list element 0xb: 5 rows x 1 column (not a grid), cell layout 0xc | `ffta2dsl.py dump baserom.nds hensei 0xb` |
| preview deltas | UpdateComparisonStatsAndHelp.c:62-75 | CMP = 3, CMPSTATS[4..6] = row +8..+0xa, rest 0 | plain read |
| help | ResolveHelpContentKey.c:92-105 | selectable/current: UnitData 0x4e; else 0xcb28 / 0xcb9b / 0xcb9c, or row +6 = 0xcb2f + record index (prerequisite text, e.g. 0xcb31; BuildUnitTypeRows.c:108) | message table |

Job warnings pushed on A (ProcessUnitTypeSelection.c:55-83): 0xcb29 prerequisites lost, 0xcb2f (ability and equipment loss warning) (the same id as record 0's help base), 0xcba1 dismount. Lock rule (BuildUnitTypeRows.c:92-157): race/template filter; ability-group
learning thresholds via `Unit_SummarizeAbilityGroupLearning` (allocates, so
availability has no write-free getter); save-flag prerequisite (which flag
not established); deltas computed by temporarily writing unit->unitType
(:146-150). Native view: read the row storage.

### Abilities (views 4/5 slot 1; 15, 16, 17; 13)

Category rows (5 x 0x94; BuildAbilityCategoryRows.c:4-82): +0x88 name,
+0x8c id, +0x8e category, +0x90 bit 0 disabled / bit 1 fixed. Categories:
0x60 primary set (unit +0x0e, 0x7d0+id, fixed), 0x61 secondary set (+0x0f),
0x62 item set 0x56 (when fixed loadout), 0x63 R-ability (+0x4e, 0xbb8+id),
0x64 P-ability (+0x50). Icon element 0xa (rect +1 R, +2 P). Panel 0x22
(clear-ability button) 0x23c1 in view 5.

Ability rows (storage 0x384: header {s16 group index, s16 count, u32
groups[32]} then 0xc rows; PartyMenu_BuildAbilityRows.c:4-13): +0 name, +4 ability
id, +8 bits 0-7 max AP, 8-15 %, 16 mastered, 17 disabled, 18 AP bar on.
Drawn (UpdateAbilityListRow.c:40-57): name 0xe, AP number 0xf = learnLimit*10
(clamped 999), bar 6 = %, mastered 0x19; no current-AP number is drawn.
Progress = unit +0x52[index] bits 0-6 * 100 / learnLimit
(PartyMenu_BuildAbilityRows.c:127-134). List shapes: category layout 2 = 5 rows x 1 column, ability list layout 9 = 3 rows x 2 columns, group/alternate lists layout 0x12 = 4 rows x 1 column (dsl dump). View 16 adds a clear-ability row 0x23d8.
Group list (view 17, 0x20 x 0xc rows; BuildAbilityGroupRows.c:5-16): group
id, %, complete, selectable; panels 0x24 (ability-info button) 0x23d6,
0x25 (change-categories button) 0x23d7. Item preview (view 13,
RefreshItemLearningPreview.c:95-148): item name + icon, up to 3 rows with
job label art (context +0x84 cache), learnLimit*10, bar, mastered; no unit
progress when returning to views 0x12/0x13/0x16.

Confirms: 0xcb26 P-ability change removes equipment; first-visit tutorials
0xcb7f (ability edit), 0xcb80/0xcb81/0xcb82 (save flags 0x46-0x49).

### Status (view 9, mode 3) and Sort (view 7)

Status: one row per set status flag (0x49 flags), text 0x2ee0+flag, help
0xa028+flag (BuildUnitFlagRows.c:36-41; ResolveHelpContentKey.c:89-90).
Sort: Obj list window id at slot 4 +0x80, rows 0x23a7-0x23b4 (ids 1-14,
one per sort key; CreateSelectionWindow.c:22-28); the last (0xe) is manual
sort = grid reorder on the lineup; exit asks 0xcb76 (order-change confirm)
(HandleUnitSortAndReorderMessage.c:93-100).

### Dismiss / Hire / Turn Away (TS 24, then slot 3)

| step | message | evidence |
|---|---|---|
| Dismiss confirm (stack: 0xcb96 dispatched warning first, then 0xcb77) | 0xcb96, 0xcb77 | PollCommandSelectionWindow.c:92-104; OpenActionMessageWindow.c:54-66 |
| Hire / Turn Away confirm, unit name argument | 0xcb7b, 0xcb7e | OpenActionMessageWindow.c:42-53 |
| farewell line beside the face (side-sliding window, group 48) | 0xbb80 + UnitData 0xb5 + rand%3 | HandleUnitRecordActionMessage.c:125, :135-148 |
| dispatch cancelled / joins / clan full / reserved-unit slot | 0xcb97, 0xcb7d, 0xcb7c, 0xcb9d | HandleUnitRecordActionMessage.c:178-221 |
| Fitting Room bill (choices) | 0xcb71 / 0xcb72 not enough gil | OpenActionMessageWindow.c:76-90 |

## 3. Text

shop.md section 3 rules (group = id/1000; never `Msg_GetString`). Bases: job 0x3e8, set 0x7d0, ability 0xbb8, item 0x2af8, status 0x2ee0; help 0x7530 sets, 0x7918 abilities, 0x9858 items, 0xa028 status; menu group 9; party messages group 52; farewells group 48 (HandleUnitRecordActionMessage.c:70, :121-122). Groups loaded per view (CTX+0x605) not inventoried.

## 4. Art sources

| graphic | source | evidence |
|---|---|---|
| list windows, frames, tabs, bars, marks | DSL `hensei` (layouts 0, 2-4, 9-0x13; textures Hensei, Hensei_4bit, win_misk, win_sys_1, win_title) and `hensei_item` (0x10-0x14; + com_signal, Hensei_Item_Tab, com_figure) | BeginUiResourceLoads.c:19-41; `tools/ffta2dsl.py dump baserom.nds hensei`; dsl.md |
| item icon strip `hensei_icons` (8 x 3) | ItemIcon_CreateTextureStrip | BeginUiResourceLoads.c:26; shop.md section 4 |
| job labels (item preview rows) | `JobLabel_GetOrCreateTextureCacheEntry(3)`, shop.md job label | BeginUiResourceLoads.c:27 |
| unit card | DSL `bt_status` layout 1/2, face.pak | battle.md; MenuUnitListRuntime.c:811 |
| unit sheet | nc.pak 0x25-0x2b, 0x40 | sprites.md "Menu graphics resources" |
| lineup sprites | unit sprite sets (UnitData 0x53/0x57) | MenuUnitListRuntime.c:329-334 |
| atl.pak menu unit images | not used: every caller of `MenuGraphics_BeginUnitResourceRead` / `FindUnitSpriteGroup` is a src/main/MenuGraphics* file (grep), none in ov011 or ItemInfo* | |

## 5. Actions (inject as DS input)

| sub-state | input | effect | evidence |
|---|---|---|---|
| roster | D-pad, or press/repeat on the map away from the cursor (steps toward it) | cursor tile; unit on the tile becomes selected, card refreshes; empty tile hides the card | ProcessTask.c:500-510; main/MapCursor_HandleTileInput.c:60-84 |
| roster | L / R (repeat) | previous / next entry, cursor jumps to it (refused when CTX+0x620 bit 6 clear) | ProcessTask.c:495-498; HandleUnitCycleInput.c:17-35 |
| roster | A, or release inside the cursor rect with no other hit rect | open the command menu (TS 54 -> 9 -> 11) | ProcessTask.c:416-432, :483-492, :512-535 |
| roster | B or release on panel 0x26 | leave (buzz when bit 4 clear); mode 5 with a bill -> 0xcb71/0xcb72 | ProcessTask.c:436-482 |
| roster | X or release on panel 0x23 | inventory browser (view 19), modes 0/4 | ProcessTask.c:434-458 |
| command menu | Up/Down/touch, A, B; L/R cycle unit; X / panel 0x23 inventory browser (view 18) | Obj status 7 -> view; 8 = disabled row (0xcb75 when dispatched, else buzz); 9 -> back to roster | PollCommandSelectionWindow.c:39-172 |
| list views | A confirm, B close, Y or panel 0x20 help, L/R cycle unit (views 2-6, 9), X or panel 0x22 Remove / Clear (when shown) | UiList events 0x8001-0x8005 | PartyMenu_HandleListMessage.c:67-92, :148-187; main/UiList_HandleInput.c:21-49 |
| list rows | touch on list window +0x88 HitRectSet; outside touch cancels in views 2-6, 9, 13 | | InitConfiguredWindow.c:48-50; CreateChildWindows.c:90, :105 |
| candidate list | Left/Right or tab touch (tabs panel rowStorage+0x40) bank; R / panel 0x49 item abilities (view 13); L sheet item/unit; Y sort (inventory browser, 0xcb92); A equip / pick-drop reorder | | HandleBankedListMessage.c:212-433; FindBankedListTouchHit.c:8-21 |
| ability lists | L/R cycle displayed set (view 15); R / panel 0x49 / 0x24 / 0x25 per window | | ProcessPreviewListInput.c:21-73; HandleAbilityGroupListMessage.c:97-179 |
| job list | A change (warnings from CTX+0x614 stack), B back, Y help, L/R unit | | HandleUnitTypeListMessage.c:84-150 |
| confirmations | A / touch on choice; B = cancel | choice in CTX+0x5f0 | PollChoiceTaskState.c:10-43 |
| manual sort | D-pad/touch moves the picked unit; A or tap drops; B restores | | ProcessUnitGridReorderInput.c:31-117 |

## 6. Write-free getters

Write-free (only locals or the caller's buffer): `Unit_GetProperty`
(main/Unit_GetProperty.c:3-62), `Unit_GetDataProperty` -> `Unit_HasResettableType`
-> `UnitData_GetProperty` -> `SystemData_GetTable` (SystemDataTableLoads.c:85-91),
`Unit_CalculateEquipmentStats(out, unit, override)` and
`Unit_CalculateDerivedProperty` (relocs reach only ItemData_GetRecord,
SaveData_GetByteVariable and the two property getters; no divider),
`ItemData_GetRecord`, `ItemMenu_GetItemCategory`,
`Inventory_GetOwnedEntryByOrdinal`, `AbilityProgress_GetDisplayValue`,
`GetSelectedEntry`. Caveat: `ItemData_GetRecord` returns 0 while the item
table loads and `Unit_CalculateDerivedProperty` dereferences it unchecked
(main/Unit_CalculateDerivedProperty.c:56-59).

Not write-free: `Msg_GetString` (FX_ModS32), `Unit_SummarizeAbilityGroupLearning`
(heap), `MeetsCurrentUnitTypeLearningRequirements`, `BuildAbilityRows` (heap),
`Unit_PreviewEquipmentAbilityChange` and `BuildUnitTypeRows`/`BuildEquipmentSet`
(temporary unit writes), `ItemInfo_PreviewEquipmentStats` / `SetComparisonItem` /
`ShowEquipment` (globals), `MenuUnitSprite_ReleaseEntryAnimation` (clears unit
flag 0x2000, MenuUnitListRuntime.c:364-368). Unverified callees:
`Unit_CheckEquipmentCandidate`, `Unit_GetEquipmentSlotAbilityLossMask`,
`Unit_GetAbilityProgressPointer` (out-parameters only as far as read).

## 7. Verdict on the existing reader (widescreen-redesign `screen_layout_party_click`, lines 58-114 of port/runtime/layout_game.c)

| claim | verdict |
|---|---|
| party +0x608 count, +8 entries | confirmed (party_menu.h:142, :209) |
| entry +0x6e/+0x6f tile | confirmed (FindEntryAtTile.c:15; MenuUnitListRuntime.c:630-631) |
| entry +0x14/+0x24/+0x26/+0x42/+0x58 sprite fields | confirmed (include/sprite_instance.h:78-115) |
| MAP_CURSOR mode 5, +3, +4, +6/+8 | confirmed; state 53 forces mode 5 (ProcessTask.c:411-413) |
| party +0x620 flags | bit 6 is unitCycleEnabled: it gates L/R only; mode 1 clears it but still accepts A/tap, so the reader wrongly refuses clicks there |
| task +8 == 53 | confirmed: the roster idle state (scene path only) |
| tap at the sprite foot | not established that it lies in the cursor rect (ProcessTask.c:419-432) |

## Item Info pages (designed 2026-12-02)

From the candidate list, L opens Item Info's permission page and R the
item's ability preview (view 13); the view draws both in the kit, with the
shop's drawers (`port/ui/item_info.c`, `read_item_info.c`).

- Permission page: `gItemInfoState` +0x20 and +0x28 both 1, item +4; the
  page clears the sheet's unit (+0x14 = 0) and shows detail view 0
  (permissions fixture, physical frames 7300 and 8000). The jobs are read
  as for the shop (shop.md section 1): 56 job labels in this save. The
  page replaces the rail and the sheet; the candidates or the preview stay
  in Detail.
- Preview (view 13, slot 6, root `PartyMenu_HandlePreviewListMessage`
  0x021385e8): window +0x208 item, +0x218 row storage. Rows at +0x6d4 (12
  each: +0 ability, +3 no job, +5 job label, +6 max AP) as in the shop;
  the shown rows at +0x6ac (12 each, +8 bits 0-7 max AP, 8-15 percent, 16
  learned, 18 progress shown). The view shows each row's AP, job and the
  unit's progress bar, and the selected ability's help (group 31) under
  them. Keys (PartyMenu_ProcessPreviewListInput.c): Y help, L the
  permission page, R back to the candidates; B through the list.
- Fixture: party-permissions (7300 candidates with the page, 8000 and 8550
  the preview with it). Not exercised: the preview without the page, and
  a unit with progress on the ability.

## Gaps

- DSL element-by-element tables for hensei / hensei_item (only list shapes
  and the slot cell were dumped); sheet stat labels live in nc.pak tilemaps.
- Physical screen order in this scene; list windows' engine.
- Entry mode 6 writer; meaning of unit property 4 (Dismiss/Turn Away gate).
- Save flag tested by the job prerequisite; job availability needs a heap
  call, so a native view must read the job list's row storage while open.
- Platform art, Fitting Room view 21 internals (shop.md ItemMenu equipment
  list), battle item list (mode 7, view 22) arguments.
- Message groups per view (CTX+0x605) and Obj window status 8 meaning.

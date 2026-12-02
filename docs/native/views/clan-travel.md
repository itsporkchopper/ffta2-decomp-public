# Travel and clan views: per-sub-state inventory

What a native one-screen view needs to redraw the world map, area map,
map menus, clan menu and pub quest screens from RAM reads and to drive them
with injected DS input. Same form as shop.md and battle.md; keys, touch
flags, HitRectSet, Obj windows and text panels are as in shop.md (header)
and windows.md. Paths are `src/main/` unless a module is named.
`symbols.txt` is `config/usa/arm9/symbols.txt`; ov003/ov006/ov007 symbols
are valid only while that overlay is loaded. Everything here is code
reading; nothing was checked at run time.

Abbreviations: CLF = MenuWidgetCompositeListFlowRuntime.c (clan menu flow),
TEF = MenuWidgetTimedEntryFlowRuntime.c (pub flow), SUB =
MenuGraphicsSubScreenMenuRuntime.c (clan card), MFH =
include/menu_widget_flow.h, WST = include/world_map_state.h. "Entry" in
the code is a quest (id 0..0x1ff).

## RAM anchors

Save fields (`gMainSaveBlock` 0x0212b0a0, symbols.txt:7941;
include/save_data.h):

| name | address | type / meaning | evidence |
|---|---|---|---|
| calendar | 0x0212b0e0 (+0x40) | u8 1..0xf0; month = (v-1)/20+1, day = v%20 or 20 | save_data.h:85-87; SaveData_GetCalendarMonth.c:5-6; SaveData_GetCalendarDayOfMonth.c:5-8 |
| clan name | +0x18, 0x14 bytes encoded text (substitution 1) | | save_data.h:79-81; Text_ResolveSubstitution.c:25-26 |
| gil / CP | +0x265c u32 / +0x2660 u16 `chargeAmount` (shown as Clan Points) | | save_data.h:191-194; UiWindowEntryResults.c:131-135 |
| talents | +0x2664 u8[4], 1..99 | | save_data.h:196 |
| clan title | +0x2668 `counterAdjustmentRecordId` (also the shop price record) | | save_data.h:199 |
| story state | +0x2674 u16 (`EventScript_GetSavedEventState`) | | EventScript_GetSavedEventState.c:5 |
| flag f | bit f&7 of byte +0x2694+f/8 | | save_data.h:203; SaveData_GetFlag.c:4-8 |
| byte var n | +0x2794+n; v(0x14) in-area, v(0x15) current node, v(0x16) current area, v(0xc3) auction month | | save_data.h:204; WorldMap_RunAreaMap.c:109, :114; WorldMap_TravelWorldRoute.c:136, :145 |
| quests | +0x2a90 + 4e: b0 bits 0-3 state 0-14, bits 4-6 result; b1 days left; b2 order; b3 node or evaluation byte | | save_data.h:207; include/entry_state.h:24-45 |
| quests completed | +0x3390 13-bit `flaggedEntryCount` | | save_data.h:166; SaveData_GetFlaggedEntryCount.c:6 |

Travel (scene 4, ov003):

| name | address / path | evidence |
|---|---|---|
| MAP | `gWorldMap` 0x0213f0a0 (ov003 symbols.txt:175) -> heap 0x8dc4; 0 before init and after exit | WST:8-26; WorldMap_Init.c:121; WorldMap_Exit.c:98 |
| MAP+0xec/+0xf0 | scroll x/y, fx12 (layer at -scroll>>12) | WST:136-137; WorldMap_HandleMapViewMessage.c:166-167 |
| MAP+0x100 | cursorAreaId (s16, 0 = none) | WorldMap_UpdateCursorArea.c:9-10 |
| MAP+0x106/+0x108 | cursor / info node, local index (global = + areaNodeRanges[area].first) | WorldMap_UpdateNodeInfoPanel.c:31; WorldMap_UpdateAreaCursor.c:45-113 |
| MAP+0x110 | zoom float, 1.0 world, 2.0 area | WorldMap_EnterAreaView.c:77 |
| MAP+0x118/+0x11c | area translation fx12 | WorldMap_HitTestSelectedNode.c:11-12 |
| MAP+0x144..0x174 | UiObjs: mapView, areaTexture, layout B, C, D, E, F, areaLabel, nodeInfoPanel, areaInfoPanel, overlay, airLine, menuButton (+0x174) | WST:165-177 |
| MAP+0x1bc/+0x1c0 | cursor / party-marker effect slots: +4/+8 pos fx12, +0x50 drawn | WST:195-196, :40-54 |
| MAP+0x7df0/+0x7df8 | route edge count (0xffff none) / edges | WST:209-212 |
| MAP+0x8360/+0x8364 | area node entries (0x30: +4 x, +8 y, +0x14 effect kind, +0x18 global id) / count | WST:58-77, :222-223 |
| MAP+0x837c/+0x8388 | cursor-area label / node-name TextObject ids (-1 none) | WST:232, :236 |
| MAP+0x8378 | area overlay opacity 0..31 | WST:231 |
| MAP+0x8398 | weather 0-3, -1 none | WST:246 |
| MAP+0x839c | areaViewActive | WST:248 |
| MAP+0x8474/+0x8874/+0x8878 | area jump list s8[], count, index (list[0] = current area) | WorldMap_BuildAreaJumpList.c:23-25, :44, :79 |
| tables | MAP+0x13c area node ranges (8 B x 21), +0x140 node definitions (24 B x 138) | include/world_map_data.h:10-49; WST:163-164 |
| ship mode | 0x0212ef09 (`gEventScriptState`+0x39) != 0 = airship travel | EventScript_GetWorldMapShipLineTravelMode.c:4; WorldMap_Main.c:62 |
| menu resume | 0x0213143c main-menu cursor, 0x0213143e resume state (2 = back from a scene) | symbols.txt:8169-8172; ov003/WorldMapMenus.c:159, :187-194 |

Clan (scene 2, ov007):

| name | address / path | evidence |
|---|---|---|
| PUB | `gMenuWidgetTimedEntryFlowState` 0x02131b7c (symbols.txt:8251): +0 WIN, +4 DATA | TEF:10-16 |
| WIN (UiObj 0xe4) | +0x7c flow state (0x19 done), +0x7e requirement mode, +0x80 deficit code, +0xc8 message host, +0xcc choice host, +0xd0 list host, +0xd4 composite | MFH:220-245 |
| DATA (0x67c) | +0 choice 0-4, +1 list preset, +4 entry id (0xffff none), +6 sort view per preset, +0xc list workspace | MFH:248-267 |
| CLAN | `gMenuWidgetGridContentFlowObject` 0x02132400 (symbols.txt:8320): +0 CTRL (0 = no flow), +8 MODEL | CLF:16-24 |
| CTRL (0xa8) | +0x7c flow state (0x17 done), +0x7d result, +0x84 choice list {count; {enabled, code} x7}, +0x94 choice host, +0x98 list host, +0x9c composite, +0xa0 entry grid | MFH:297-312 |
| MODEL (0x688) | +0 row code, +1 flow kind, +2 list preset, +6 entry id, +8/+9 sort views, +0xc list workspace | MFH:315-340 |
| list workspace | +0 record count, +1 selected record; +0x404 records x 0xc {u8 type, u8 rowOffset, u16 count, u16 firstVisible, u16 selected, u16 *ids} | MFH:160-185 |
| source | `gMenuWidgetResourceSource` (ov007 0x02142970): 0 pub, 1 clan menu, 2 dispatch; +4 fee adjust | ov007 symbols.txt:409; CLF:742; TEF:780 |
| DISPATCH | `gClanPubWindow` (ov007 0x02142960): +0x7c state 2 create, 4 slots, 5 browse, 6 message, 8 unit pick | ov007 symbols.txt:406; ov007/ClanPub_SetState.c:71-205 |
| quest table | system table 11: word at 0x02131458+8*11 -> 512 x 100 B; 0 while unloaded | include/system_data.h:25; SystemData_GetMenuEntryDefinition.c:3-14 |
| quest record | +0 type (2 dispatchable kind, 4 trial), +2 rank, +0x10 days, +0x13 fee/100 (/10 for type 4), +0x14/+0x18 required items, +0x1c talent thresholds[4], +0x2a dispatch allowed, +0x2d detail offset | include/entry_data.h:31-88 |
| CARD | `gMenuGraphicsSubScreenMenuControl` 0x021318ec (symbols.txt:8223): +0 cached day, +4 reset pending, +0xc taskReady, +0x10 updatesSuspended, +0x14 resourcesLoaded | include/menu_graphics_sub_screen_menu_control.h:6-14 |
| counters | 0x0211e47c s8 dispatched units, 0x0211e47e s16 quests accepted; -1 = stale | symbols.txt:7485; MenuWidget_GetStateFilteredAssignedUnitCount.c:4-11; MenuWidget_GetTypeOneAndTwoStateFilteredEntryCount.c:4-11 |

Overlay task per submode: 4 `MenuWidget_RunHostListOverlayTask` (pub), 6
`MenuWidget_RunCompositeListOverlayTask` (clan menu)
(Scene_StartRuntimeTasks.c:57-63). Submode = the argument of
`EventScript_QueueSceneEntry` (EventScript_QueueSceneEntry.c:15-27).

## 1. Sub-states

| sub-state | RAM condition | evidence |
|---|---|---|
| World browse | MAP != 0, +0x839c == 0, v(0x14) == 0, ship mode 0, menuButton +0x78 bit 2 set, no current Obj list window | WorldMap_Main.c:77-138 |
| World travel | as browse, cursor slot +0x50 == 0 while the marker slot moves; the date advances per leg | WorldMap_Main.c:121-133; WorldMap_TravelWorldRoute.c:116-117, :147 |
| Airship line | ship mode != 0, MAP+0x170 != 0, button hidden; visible width +0x8888 grows to +0x8884 | WorldMap_Init.c:173, :250, :307; WorldMap_ShipLineTravelTask.c:91 |
| Area loading | v(0x14) == 1, +0x839c == 0 | WorldMap_RunAreaMap.c:109-113, :150 |
| Area zoom in / out | +0x839c != 0, opacity +0x8378 rising / falling; zoom-out runs with v(0x14) == 0 | WorldMap_EnterAreaView.c:67-86; WorldMap_ExitAreaView.c:61-70, :118; WorldMap_RunAreaMap.c:302-303 |
| Area browse | v(0x14) == 1, +0x839c != 0, +0x8378 == 31; input ignored while any flag 0x58d+node of the area is set | WorldMap_RunAreaMap.c:190-276 |
| Area travel | area view, area slot 0 (+0x1c4) moving, cursor slot +0x50 == 0 | WorldMap_TravelAreaRoute.c:104-106 |
| Node menu (the node's building choices) | area view, current Obj list window, row item ids all 0 | ov003/WorldMap_RunNodeMenu.c:98-151 |
| Main menu (X) | current list window with row ids {0,1,2} | ov003/WorldMapMenus.c:164-171 |
| System menu | current list window with row ids {0x2345, 0x2346, 0x2348} | ov003/WorldMapMenus.c:62-68 |
| Auction opened / closed notice | kind-1 Obj window; which one = auction flag bit flip (message id not kept, windows.md:47) | ov003/WorldMap_UpdateAuctionState.c:29-74 |
| Quest result popup | `gUiWindowEntryResultSequenceObject` 0x02131ce4 != 0 (symbols.txt:8288) | ov003/WorldMap_ProcessPendingActions.c:51 |
| Clan menu list | CLAN+0 != 0, CTRL+0x7c in {3, 4}, CTRL+0x94 != 0 | CLF:263-267, :462-485 |
| Clan row 0: accepted-quest list | CTRL+0x7c 6-8, MODEL+1 == 0, MODEL+2 == 2 | CLF:271-290, :502-523 |
| Clan row 1: quest-result grid | CTRL+0x7c 12-17 (CTRL+0xa0 != 0); 16/17 details hidden/shown | CLF:347-361, :643-667 |
| Clan row 3: rumor / notice list | CTRL+0x7c 6-8 (7 = selection host active, for every sub-screen below), MODEL+2 == 5 | CLF:277, :284, :502-523 |
| Clan row 4: owned-loot window | CTRL+0x7c 6-8, MODEL+1 == 1; ItemSelect window (+0x7c kind 0x13) | CLF:281; ItemSelectWindowRuntime.c:114 |
| Clan rows 5-6: privilege / law lists | MODEL+1 == 2; indexed message host (kind 0x12) variant +0x84 = 0 / 1 | CLF:284-285; include/menu_widget_kinds.h:703-722 |
| Clan row 2: territory map | leaves to scene 6 (ov006); back via QueueSceneEntry(6) | CLF:471-474, :894-897; ov006/WorldMapMiniRuntime.c:1177-1186 |
| Pub greeting / choice | WIN+0x7c 2-6, WIN+0xcc != 0; DATA+0 = highlighted choice | TEF:220-256, :473-509 |
| Pub list | WIN+0x7c == 9 (WIN+0xd0 != 0); DATA+1 = preset | TEF:261-264, :519-538 |
| Detail pages (pub WIN+0x7c 11-12, clan CTRL+0x7c 9-10, 18-19) | composite != 0; page 0 briefing, 1 requirements, 2 type/rewards, 3 dispatch preview; rumors and notices have one page | MenuWidget_GetCompositePageView.c:5-10; ov007/MenuWidget_RefreshContentListView.c:24-37 |
| Accept / cancel question | composite choice window != 0; kind from `MenuWidget_ResolveCompositeInputAction` | ov007/MenuWidget_HandleCompositeMenuInput.c:63-79; ov007/MenuWidget_ResolveCompositeInputAction.c:21-36 |
| Fee / deficit outcome (pub only) | WIN+0x7c 14-18; WIN+0x80: 1 gil, 2 items, 4-7 talents; +0x7e 0 ok, 1 deficit, 2 cancel | TEF:279-319, :617-735 |
| Dispatch party | overlay task phase 5-9 with `gClanPubWindow` != 0; submode unchanged | TEF:947-1001; CLF:889-953; ov007/ClanPubWindow.c:42-140 |
| Upper-screen clan card | scene 4, scene 6 (Territory), or scene 2 submode 3-6 (descriptor 3); drawn while CARD+0xc == 1 and CARD+0x10 == 0 | MenuGraphics_ResolveSceneIndex.c:10-20; MenuGraphicsSceneTasks.c:50-59; SUB:272-281 |

Screens: every ov003 UiObj, Obj window and TextObject is engine A 3D
(Graphics_ConfigureDisplayLayout.c:109-124; Scene_DrawUiTask.c:60-64); the
clan card is the sub engine (BG0/BG2 + OBJ, SUB:155-160). The engine of the
ov007 panels is not established; which physical screen engine A uses is
not established (windows.md section 3).

## 2. Elements

### Clan card (sub engine; world map, area map, shop, pub, clan menu)

nc.pak entries 0xb BG palette, 0xc BG0 chars, 0xd BG0 map, 0xe BG2 map,
0xf OBJ palette, 0x10 sprites (SUB:155-160); positions `SubResPos.bin`
section 0 -> 0x02131aa0 s16[52] (SUB:207; symbols.txt:8237), values not
decoded. Labels, frame and talent names are BG tiles (no message).

| element | drawn by | data | native |
|---|---|---|---|
| clan name | SUB:263-271 | save +0x18 when story state >= 0x46, else 9154 (placeholder name) | read text bytes |
| clan title | SUB:395-411 | 7000 + save +0x2668 when nonzero | message table |
| talents 0-3: 2 digits, bar | SUB:283-352 | save +0x2664+i, capped 99; bar x = pos[13+i] - 0x60 + v*0x44/99; which byte is which talent not established | plain read |
| CP (4 digits) / gil (8 digits) | SUB:354-357 | save +0x2660 / +0x265c | plain read |
| members / dispatched (2 digits each) + up to 12 unit icons per row (sprite 1 = dispatched) | SUB:358-378 | `UnitRoster_CountUnits`; counter 0x0211e47c | roster scan; plain read |
| areas held (2 digits) | SUB:379-387 | areas 1-19 with `Auction_GetEffectiveAssignmentCode` == 0x20 | getter (write-free, shop.md) |
| quests accepted / completed (3 digits; completed capped 300 with sprite 26) | SUB:388-394 | 0x0211e47e; save +0x3390 | plain read |
| date | SUB:415-430 | 9184+day (day ordinal) + 9000 (connector word) + 9000+month (month name) | calendar byte |
| auction countdown | SUB:431-472 | days, when v(0xc3) != 0 | `SaveData_GetDaysUntilCalendarDate` not read |
| emblem | not drawn by SUB | | not established |

### World map (DSL `World_gra`, WorldMap_Init.c:158)

| element | drawn by | data | native |
|---|---|---|---|
| map art + 20 area shapes | WorldMap_HandleMapViewMessage.c:49-168 | layout 0: area a = element a+6; hidden unless flag 0x50+a; selected palette for cursorAreaId; pulse on areas linked from a visited node | flags + MAP fields |
| area rects | :58-68 | MAP+0x83a0 {x,y,w,h} x 21 | plain read |
| place markers, cursor, party marker | effect slots (EFX `c_all_worldmap`, efx.md:32): listed efx 12, cursor 4, marker 1 / 0x10 airship | WorldMap_Init.c:287-314; WorldMap_CreateEffectList.c:31-57 | slot positions; art per effect not established |
| current location | marker slot at world point of v(0x16) | WorldMap_ResetMarkerToCurrentArea.c:9-16 | |
| cursor area name | TextObject MAP+0x837c, 4000+area, only if area enabled and ship mode 0 | WorldMap_CreateCursorAreaLabel.c:21-37 | TextObject +0x11c |
| area description (3 lines) | areaInfoPanel, layout 0x12 text 4-6 | 32000+area | WorldMap_UpdateCursorAreaInfo.c:44-71 |
| main-menu button | menuButton, layout 0x13, text element 2 = 9161; one hit rect flag 4 at +0x7c | WorldMap_HandleMenuButtonMessage.c:27-35 | UiObj + HitRectSet |
| airship line | `worldmap/Air_Line_1.tex` / `_2.tex`, cropped to +0x8888 | WorldMap_HandleAirLineMessage.c:29-53 | ROM |
| badge box | layout 0xb: World_win rect 16 (26x26 at 7,15) in a Weather_win frame (42x46 at -2,-2), always shown; meaning not established | WorldMap_HandleLayoutBMessage.c:23-30 | DSL |
| shortcut list | no window: list in MAP+0x8474, stepped with L/R | WorldMap_HandleCursorInput.c:7-26 | plain read |

DS positions from `ffta2dsl.py dump baserom.nds World_gra` (US; object at
its layout origin, dsl.md): button 0x13 origin (180,-2) 84x20, text (183,-2);
area label 0x10 text (6,-1) 144x16; area panel 0x12 frame (2..254,142) h 48,
text rows (8,145/158/171) 248x13; node panel 0x11 frame y 137..192, name bar
y 125 (x 40..216), text rows (38,138/151/164/177) 212x16, illustration
group 6 at (3,139) 32x53; map layout 0 is 408x300 with areas as images at
their map positions.

### Area map

| element | drawn by | data | native |
|---|---|---|---|
| area picture | areaTexture obj, scale 0.5 -> 1.0, alpha = opacity | `worldmap/%02d.tex` (header w, h, format +4, palette +6/+8, pixels +0x10) | WorldMap_HandleAreaTextureMessage.c:22-40; WorldMap_LoadAreaMap.c:120-168 |
| nodes, routes | `worldmap/AREA_%02d_%s.bin` points and splines; hidden-node pictures `worldmap/kakusi/node%03d.bin` blitted in | WorldMap_LoadAreaMap.c:127-131; WorldMap_BlitNodeImages.c:23-58 | ROM |
| area-view frame | layout 2: 256x192 World_win 9-slice, opacity MAP+0x8378, hidden at 0 | MAP+0x8378 | WorldMap_HandleAreaViewOverlayMessage.c:28-42 |
| weather overlay | layouts 0xc-0xf by MAP+0x8398 | ov003/WorldMap_HandleAreaViewLayoutCMessage.c:27-45 | DSL |
| current area label | layout 0x10 text, 4000 + v(0x16) | WorldMap_HandleAreaLabelMessage.c:31-41 | |
| node name | TextObject MAP+0x8388: 5000+node (node 0x29 uses 5138 before story 0x14a) | WorldMap_UpdateNodeInfoPanel.c:31-44 | TextObject +0x11c |
| node description (<= 4 lines) | nodeInfoPanel, layout 0x11 text 0xb, 0xe, 0xf, 0x10: 33000+node, or 35000+quest when a quest maps to the node | WorldMap_UpdateNodeInfoPanel.c:45-75 | message table; node lookup not audited |
| node illustration | layout 0x11 element 6 callback; `worldmap/node_gra.bin` record node*0x810: 32x48 texels + 0x200 palette | WorldMap_LoadNodeGraTexture.c:42-78; WorldMap_DrawNodeImage.c:9 | ROM |

### Map menus (Obj list windows, windows.md section 2)

| menu | rows (message) | gate | action | evidence |
|---|---|---|---|---|
| Main (X) | 9026 (unit row), 9027 (clan row), 9028 (system row) | first two disabled when story < 0x46 | QueueSceneEntry(10) party / (6) clan menu / system menu | WorldMapMenus.c:164-227 |
| System | 9029 (save row), 9030 (load row), 9032 (config row) | Save disabled by two flags | scene 8 / scene 8 / options menu | WorldMapMenus.c:62-124 |
| Node (build order) | 9022 (pub row), 9023 (shop row), 9025 (airship row), 9024 (auction row), 9104 script row; each only when its node-definition bit is set | Shop disabled when story < 0x5a | QueueSceneEntry(4) pub / (3) shop / (5) / (2) / (0xd) | WorldMap_RunNodeMenu.c:98-211 |

### Clan menu list (layout `pub_clan`, CLF:699)

Row code c = 0..6, label 17071+c (MenuWidget_HandleValueChoiceHostMessage.c:97);
enabled bits are CTRL+0x84. Row cursor: choice request +0xfa
(UiWindow_GetRequestChoiceIndex.c:3-8).

| c | label | enabled when | opens | evidence |
|---|---|---|---|---|
| 0 | quest-list row | a quest matches filter 0x2100 (accepted / dispatched) | list preset 2 | MenuWidget_BuildGridContentChoiceAvailability.c:48-52 |
| 1 | quest-report row | a quest has a result code | entry grid, DSL `quest_report` | MenuWidget_BuildGridContentChoiceAvailability.c:53-57; ov007/MenuWidgetEntryGridResourceNames.c:4-6 |
| 2 | territory row (17078 placeholder when disabled) | story state >= 0x17c | scene 6 (ov006) | MenuWidget_BuildGridContentChoiceAvailability.c:58-62; MenuWidget_HandleValueChoiceHostMessage.c:98-99 |
| 3 | rumor / notice row | a rumor or notice in state 3 | list preset 5 | MenuWidget_BuildGridContentChoiceAvailability.c:63-69 |
| 4 | loot row | any owned item 0x1af..0x27a | ItemSelect window (`shop_menu`) | MenuWidget_BuildGridContentChoiceAvailability.c:70-74 |
| 5 | privilege row | a table-35 privilege flag set | indexed host variant 0 | MenuWidget_BuildGridContentChoiceAvailability.c:75-79 |
| 6 | law row | a flag 0x654+i set, i < 0x48 | indexed host variant 1 | MenuWidget_BuildGridContentChoiceAvailability.c:80-84 |

### Quest lists (pub and clan; `pub_clan` layout 0 row, ov007/MenuWidget_HandleListMessage.c:63)

Presets (ov007/MenuWidgetListPresets.c:9-14): {rows, record types, sort views}:
0 {8; 0; 2,1,6}, 1 {7; 1,2,3; 1,5,4,3}, 2 {7; 4,5; 1,4,3} (also the clan
row 0 list), 3 {8; 6}, 4 {8; 7; 2,1,6}, 5 {7; 7,0; 2,1,6}. Pub choices 0-4 map to labels
17001-17005 (MenuWidget_HandlePackedChoiceHostMessage.c:125).

| element | drawn by | data | native |
|---|---|---|---|
| tabs (text choice, <= 3) | ov007/MenuWidget_HandleTextChoiceMessage.c:81-100 | label by record type: 0 17055, 1 17006, 2 17007, 3 17008, 4 17009, 5 17010, 6 17004, 7 17056 | ov007/MenuWidgetDisplayRecordData.c:67 |
| sort line | text panel 0x63: 17012 (sort prefix) + view names 17013, 17017, 17016, 17015, 17014, 17018 (views 1-6) | ov007/MenuWidget_UpdateIndexedTextPanel.c:18-27; MenuWidgetDisplayRecordData.c:69 | sort keys MenuWidget_GetHalfwordContentSortKey.c:6-41 |
| quest name | row element 5 | 6000+quest | ov007/MenuWidget_DrawEntryValueListItem.c:36 |
| new mark | element 4 | flag 0x2e0+quest | :34 |
| rank | number element 7 | record +2 | :38 |
| days | number 0xa; 0 -> dash rect 0x23 | state 2: record +0x10, else save b1 | :39-56 |
| fee | number 0xe, record types 1, 2, 3, 6 | `MenuWidget_GetEntryRequiredAmount` | :60-68 |
| dispatch icon | element 0x13 rect 8, rect 7 when dispatched; types 4, 5 | type 2 and +0x2a | :69-79 |
| rumor / notice row | 8000+id / 10000+id | ov007/MenuWidget_DrawIndexedMessageRow.c:12; ov007/MenuWidget_DrawIndexedMessageImageRow.c:15-23 | |
| cancel button | text panel 0x60, 0x23de | ov007/MenuWidget_HandleListSelectionMessage.c:114 | |

### Quest detail (composite menu; same file layouts 2, 5, 10, 0xd, 0x10, 0x12)

| element | drawn by | data |
|---|---|---|
| header: name, rank, days, fee, new mark | ov007/MenuWidget_UpdateEntryPanelTextAndNumbers.c:35-109 | as rows |
| page 0 briefing | ov007/MenuWidget_SetupStringList.c:11-27 | `system/rom/JH_questtext_%d.pak` entry = quest, table at +2, segments (ov007/MenuWidget_ConfigureCompositeMenu.c:49-66; UiWindowResourceLoadRuntime.c:744-790); rumors `JH_uwasatext`, notices `JH_freepapermes` |
| page 1 requirements | ov007/MenuWidget_UpdateEntryGroupDisplays.c:35-83 | items +0x14/+0x18, talents +0x1c, recommended groups +0x2f; headers 17021 (items required), 17022 (talents required), 17023 (recommended groups) (element mapping not decoded) |
| page 2 type, rewards, rules | ov007/MenuWidget_UpdateEntryDetailMessages.c:19-51 | 17026 (type prefix) + 17035+offset (the quest-type names); 0x4283 (reward prefix); 0x4284/0x4285 dispatch yes/no; 0x4289/0x428a cancel rule; item rewards via `MenuWidget_GetEntryResultValues` (gil / CP / AP field mapping not established) |
| page 3 dispatch preview | ov007/MenuWidget_DrawUnitPreviewListRow.c:33-70 | unit name and level per destination; 17058 (destination prefix) |
| page dots | number row layout 5, when pages > 1 | MenuWidget_HandleCompositeMenuMessage.c:98-133 |
| accept / cancel window | gMenuWidgetChoiceWindowMessageIds by kind: 2 45001 (accept question; three choices), 3 45003 (two choices), 4 45002 (cancel question), 5 45004, 7 45005 (completable by dispatch), 9 45057 (dispatched, days remaining), 10 45009 (acceptable in substitution 37 days), 11 45010 (already completed), 15 45013 (quest limit of 15) | ov007/MenuWidgetChoiceWindowOptions.c:3-11 |
| pub lines | 45017 (greeting), 45029 fee too high, 45034 (fee statement, substitution 12) | TEF; ov007/MenuWidgetTimedMessagePresets.c:6-26 |
| top-screen type | sub-display message 17035+offset | TEF:960-962; CLF:916 |
| gil plate | numeric window | TEF:158-169 |

### Quest-result grid (`quest_report` layouts 0, 2-0xa)

Cells: 20 columns from table 15 {col, row} per quest; variant from save
state (1,2 -> 1; 3-6,10,11 -> 2; 7,8,12 -> 3; 9 -> 4; 13 -> 5)
(ov007/MenuWidget_PopulateEntryGridCell.c:21-74;
ov007/MenuWidget_GetEntryDisplayVariant.c:4-30). Children: list, masked
icons, item list, scroll indicator, cell overlays, panel 0x233b, Cancel 0x71
(ov007/MenuWidget_HandleEntryGridMessage.c:108-131). Details reuse the
composite pages.

### Clan rows 2-6 (territory, rumors and notices, loot, privileges, laws)

| screen | data | text | evidence |
|---|---|---|---|
| rumor / notice list (row 3) | workspace records (rumors flag 0x184+id, notices flag 0x204+id) | rows 8000+id / 10000+id; page text source not established | MenuWidget_GetTextContentState.c:12; MenuWidget_GetMessageImageState.c:13-14 |
| owned-loot window (row 4) | window +0x374 category count, +0x376 selected, +0x378 rows {cat, offset, count, first, selected, ids*} | tab 18100+cat, name 11000+id, held count, rank marks, help 39000+id | ItemSelectWindowRuntime.c:20-36; ItemSelectCategoryPanel.c:99; ItemSelect_DrawItemListRow.c:64-80 |
| privilege list (row 5) | host +0x85 count, +0x86 selected, +0x88 indices | row 15000+i, detail 43000+i | ov007/MenuWidget_HandleIndexedMessageHostMessage.c:80-143 |
| law list (row 6) | same | row 14000+i (icon glyph, then the law name), detail 42000+i | same |
| territory map (row 2) | `gWorldMapMiniRuntimeState` 0x02136200 (ov006); DSL `mini_map` | hover area 4000+id; owner 13032 (clan) or 13000+bidder | ov006/WorldMapMiniRuntime.c:53-70, :288; ov006/WorldMapMini_HandleAreaInfoWindowMessage.c:56-63 |

Dispatch party (`pub_clan` header layout 0x10): 45055 (dispatched,
days remaining), 45056 (recall question), 45058
(assemble-parties prompt), 45062 (dispatch confirm
question) (ov007/ClanPub_SetState.c:121-143). Slot and
evaluation fields not inventoried.

## 3. Text

Message id = group*1000 + index (shop.md section 3; never `Msg_GetString`,
read `gMsgGroups` 0x0212e4e8 or the ROM). Groups used: 4 area names, 5 node
names, 6 quest names, 7 clan titles, 8 rumors, 9 menu words and date, 10
notices, 11 item names, 14 laws, 15 privileges, 17 pub/clan labels, 32 area
descriptions, 33 node descriptions, 35 quest node text, 39 item help, 42
law help, 43 privilege help, 44 auction notices, 45 pub dialogue. Which
groups are resident per scene is not established; read the pak.
Quest briefings are in `JH_questtext` (not a JD group). Resolved strings
on screen can be read from TextObject +0x11c (windows.md section 0).

## 4. Art

| graphic | source | evidence |
|---|---|---|
| world/area layouts | DSL `World_gra` 0 map, 2 area-view frame, 0xb badge box, 0xc-0xf weather, 0x10 area label, 0x11 node panel, 0x12 area panel, 0x13 button; layout 1 unused by ov003. Textures Map_under, World_gra, Eria_Weather, World_win, Weather_win (`ffta2dsl.py dump baserom.nds World_gra`) | WorldMap_Init.c:137-158 |
| world palettes | `worldmap/s_select.plt`, `s_01.plt`, `s_loca.plt`, `Wolrd_back.plt`, `Wolrd_back_2.plt` | WorldMap_Init.c:166-170, :215-218 |
| area picture / nodes / illustrations | `worldmap/%02d.tex`, `AREA_%02d_%s.bin`, `kakusi/node%03d.bin`, `node_gra.bin` | section 2 |
| markers, cursor | EFX effect indices; art not established | WorldMap_Init.c:287-314 |
| clan menu, quest lists, detail, dispatch | DSL `pub_clan` (15 layouts; textures s_win_sys_2, pub_pubmenu, pub_pubmenu_2, com_figure, pub_win, com_signal, shop_win) | MenuWidgetCompositeListResourceKeys.c:10-12; MenuWidgetTimedEntryFlowResourceKeys.c:7-9 |
| quest report | DSL `quest_report` (textures quest_report, com_swordcursor, ...) | ov007/MenuWidgetEntryGridResourceNames.c:4-6 |
| clan card | nc.pak 0xb-0x10 + SubResPos.bin section 0 | SUB:155-160, :207 |
| Territory | DSL `mini_map`, textures mini_world_back, mini_world_gra | ov006/WorldMapMiniRuntime.c:53-70 |

## 5. Actions (inject as DS input)

| sub-state | input | effect | evidence |
|---|---|---|---|
| world | d-pad held | cursor 3 px/frame, x 8..248, y 8..184 on screen | WorldMap_HandleCursorInput.c:34-59 |
| world | R / L | next / previous shortcut area (wraps) | :7-26 |
| world | B | cursor to current area | :28-33 |
| world | A | same area: enter area view; else travel by route, then enter; B or touch release stops travel | WorldMap_Main.c:117-134; WorldMap_TravelWorldRoute.c:118-123 |
| world / area | X, or release on the button rect | main menu | WorldMap_Main.c:95-116; WorldMap_IsMenuButtonTouched.c:13-14; WorldMap_RunAreaMap.c:207-219 |
| world | touch release with cursor area unchanged since press | A | WorldMap_Main.c:91-101 |
| world / area | touch held | direction keys toward the point (16x16 dead box) unless another rect is hit | WorldMap_AddTouchDirectionKeys.c:10-41; WorldMap_AddAreaMapTouchDirectionKeys.c:12-41 |
| area | d-pad | cursor, snapping to reachable nodes within 20 px | WorldMap_UpdateAreaCursor.c:90-165 |
| area | R / L, B | next / previous menu node; cursor to current node | :43-71 |
| area | A on current node | node events, then exit (kind 9), node menu (5,6,8,17-20) | WorldMap_RunAreaMap.c:226-246 |
| area | A elsewhere | travel by route, then as above | :249-271 |
| area | touch within 8 px of the info node, release on it | A | WorldMap_HitTestSelectedNode.c:10-29 |
| menus, clan list, privilege / law lists | Up/Down, A, B, touch rows | Obj list window; clan A only on enabled rows; privilege / law lists have no A | windows.md section 2; MenuWidget_HandleValueChoiceHostMessage.c:103-109 |
| quest lists | Left / Right, touch tab (flag 4) | tab | ov007/MenuWidget_HandleListSelectionMessage.c:186-217 |
| quest lists | Y or release on panel 0x63 | next sort view | :180-184, :228-244 |
| quest lists | A on a row / B or panel 0x60 | detail / back | :253-271 |
| detail | Left / Right, touch page dots | page | ov007/MenuWidget_HandleCompositeMenuInput.c:50-109 |
| detail | L / R, touch hit region (`pub_clan` layout 0xd = R) | previous / next quest | CLF:147-199; TEF:382-438; ov007/MenuWidget_MapTouchHitToPadInput.c:6-24 |
| detail | A / B | accept or cancel question / back | ov007/MenuWidget_HandleCompositeMenuInput.c:40-79 |
| report grid | d-pad, A, touch cell, release on panel 0x71 = B | grid | ov007/MenuWidget_HandleGridListInput.c:43-107 |
| owned-loot window | Left / Right, touch tab, B or panel 0x4a; A suppressed | | ItemSelectWindowRuntime.c:234-312 |
| territory map | d-pad, touch drag, B or panel 0x80 | | ov006/WorldMapMiniRuntime.c:1589-1692 |

## 6. Getters (write audit)

| getter | verdict | evidence |
|---|---|---|
| `SaveData_GetCalendarMonth` / `DayOfMonth` | write-free; `/20` and `%20` compile to `smull` (match.py asm), no divider | SaveData_GetCalendarMonth.c:5-6; SaveDataBlocks.c:15-18 |
| `SaveData_GetByteVariable`, `GetFlag`, `WorldMap_IsAreaEntryEnabled`, `WorldMap_GetAreaAt`, `EventScript_GetSavedEventState` | write-free | WorldMap_IsAreaEntryEnabled.c:5; ov003/WorldMap_GetAreaAt.c:4-18 |
| `MenuWidget_GetSavedEntryState` / `DisplayValue`, `SystemData_GetMenuEntryDefinition`, `MenuWidget_IsEntryFlagSet`, `IsEntryDispatchAllowed` | write-free | MenuWidget_GetSavedEntryState.c:4-7; SystemData_GetMenuEntryDefinition.c:3-14 |
| `MenuWidget_GetEntryRequiredAmount` | write-free; `_ffltu` / `_ffixu` have no store (match.py asm; shop.md) | MenuWidget_GetEntryRequiredAmount.c:7-39 |
| `MenuWidget_GetStateFilteredAssignedUnitCount` / `GetTypeOneAndTwo...` | write (recount when -1): read 0x0211e47c / 0x0211e47e | files above :6-8 |
| `WorldMap_BuildAreaJumpList`, `FindRoute`, `UpdateAreaEfxChoiceCache`, `UpdateNodeInfoPanel` | write | WorldMap_FindRoute.c:45-54; WorldMap_UpdateAreaEfxChoiceCache.c:12-22 |
| `MenuWidget_BuildPresetListSelectionRecords`, list builders | write (order assignment); read the workspace instead | ov007/MenuWidget_BuildPresetListSelectionRecords.c:57-73, :114-121 |
| `MenuWidget_FindNodeInfoMessageEntry`, `BuildEntryGroupDisplayData`, `GetEntryResultValues`, `UnitRoster_CountUnits` | not audited | |

## 7. Verdict on port/ui/scene.c and the redesign's `clan_screen_ready`

| claim | verdict |
|---|---|
| WORLD_MAP 0x0213f0a0, +0x174 button, +0x78 bit 2 | confirmed (WST:177; include/ui_object.h:100) |
| `!button && active_list` = MAP_MENU | too wide: the node menu, result popup, auction notice, node events and airship also hide the button (WorldMap_RunNodeMenu.c:85; WorldMap_ProcessPendingActions.c:41-74); tell menus apart by row ids |
| +0x839c != 0 = area | partly: set at zoom-in start, cleared after zoom-out; 0 while the area loads; v(0x14) covers the load |
| MAP_RESULT 0x02131ce4 | `gUiWindowEntryResultSequenceObject`, quest result popup |
| EVENT_QUEUE 0x0212ef06 | `gEventScriptState`+0x36 (include/event_script_runtime_state.h:26-49) |
| submode 4 = quest list | wrong name: the pub (presets 0-4) |
| submode 6 = clan menu | confirmed (Scene_StartRuntimeTasks.c:62-63; WorldMapMenus.c:219-224) |
| CLAN_SCREEN_CONTROL 0x021318ec +4 == 0, +0xc, +0x10 == 0, +0x14 | confirmed as the clan card control: reset pending, taskReady, updatesSuspended, resourcesLoaded |
| 0x02130174 +0xc, +0x14, +0x28 | control at 0x02130178: +8 sharedSubResourcesEnabled, +0x10 subDisplayState, +0x24 sharedSubDisplaySetupRequested (include/menu_graphics_sub_display_transition.h:13-26); their role in the card's visibility is not established |

## Gaps

- Engine/screen of ov007 panels; physical screen of engine A.
- DSL element positions for `pub_clan` and `quest_report` (only the layout
  ids above), `World_gra` layout 1 (no builder in ov003), and SubResPos.bin
  section 0 values.
- Node definition +0x15 bit order (the map markers' EFX art: round 4).
- Reward decode (gil / CP / AP / items) and requirement element mapping.
- Talent names and order on the card; emblem; story state 0x17c meaning.
- Rumor / notice page text source; what the dispatch evaluation codes
  mean for a dispatch's outcome (round 4 reads them only).
- Several getters unaudited (section 6); no run-time check of any condition.

## Run-time checks (2026-12-01, one-screen Travel and Clan hub views)

Checked against RAM dumps of the stock-map-quests clan-menu fixture
(frames 3000-5150) and the redesign's quest-journal pub dumps; the
readers and their test are port/ui/read_travel.c, read_clan.c,
read_pub.c and port/tests/travel_reader_test.sh.

- The jump list (MAP+0x8474, count +0x8874, index +0x8878) is built
  before the first L/R: 11 areas at world browse, [0] the current area.
- Effect slot positions (+4/+8 fx12) are map pixels on the world map and
  area-picture pixels in the area view (the cursor sits on node entry
  +4/+8).
- The info panels' strings are their UiText elements (UiObj +0x24
  storage, element +0x20 text): area panel ids 4-6, node panel ids 0xb,
  0xe, 0xf, 0x10; they equal messages 32000 + area and 33000 + node in
  these frames.
- `worldmap/%02d.tex` is the area at twice the world map's scale; its
  origin is the area's map rectangle (WorldMap_EnterAreaView.c:53-62).
  The world map drawn from layout 0 with s_01 / s_select and Wolrd_back
  matches the DS bottom screen in 5-bit colour over 65% of a viewport at
  scroll 48,106 (the rest: the badge box, the cursor and marker effects,
  the areas' pulse and 3D colour rounding).
- Clan menu: the choice host keeps its choice data at +0x88 (=
  CTRL+0x84) and its choice request at +0x8c (+0x80 == 0x81, cursor
  +0xfa); the request's rows are an Obj list window (kind 2, 0,40
  85x146). Choice bytes are {enabled, code}, code = row.
- Pub: 0x02131b7c holds the WIN pointer and 0x02131b80 the DATA
  pointer. The quest table is gSystemDataTables[11].value (0x02131458 +
  8 * 11; the pending word follows each value). The pub keeps its room
  loaded (Map_IsLoaded's state) in submode 4.

## Run-time checks, round 2 (2026-12-01: pub, clan sub-screens, result popup, Territory)

RAM dumps of the gated quest movie (physical frames; its game count runs
about 4210 behind, e.g. 51440 is count 47230) and of the clan-menu fixture
with rows 4-6 opened and Clan Territory entered (fixtures in
tools/native/onescreen/fixtures.tsv "pub", "clan-subs", "clan-territory").
Readers: port/ui/read_pub.c, read_clan.c, read_travel.c; test
port/tests/travel_reader_test.sh.

- Pub flow states seen (WIN+0x7c): 1 room, 2-6 greeting and the pub menu
  (an Obj list window, rows 0,102 89x84 with four choices, the cursor on
  the highlighted choice), 9 list, 10 list closing, 11 composite being
  built (its root is not registered yet for a few frames), 12 detail, 13
  detail closing, 14-18 the fee lines with the gil plate (numeric window),
  21-25 leaving. With WIN == 0 in submode 4 an event plays in the room
  with ordinary message windows (faces 190, 191, 211).
- Detail (state 12): the composite (WIN+0xd4) +0x86 quest, +0x88 page,
  +0x89 page count; its content lists (+0xec, `MenuWidgetContentLists`)
  hold the briefing's rows as string segment pointers (+0x1d6 count, +0x1e0;
  four for quest 2) and every other page's text as UiText elements of
  pub_clan layout 2. The accept question is a kind-1 Obj window (two
  choices, "No" first) under `UiWindow_HandleMessageRequest`. Rewards are
  `iconTextRows` (+0x2f4: {message, kind, value}; kind 0 the gil row 45050,
  kind 1 an item 11000+id with its count) over `iconTextSource` entries.
- Result popup (SEQ+0xac, state 4 at 40000): quest 1, 250 gil, items 477 x2
  and 565 x2, CP 2, AP 8 (shown 80), talent deltas {+1, 0, 0, +1} in the
  card's talent order; its fields are 0 before state 3. Roots
  `UiWindow_HandleEntryResultSequenceMessage` 0x02100734 and
  `UiWindow_HandleEntryResultsListMessage` 0x020ffa54.
- Clan sub-screens: CTRL+0x7c 7 with the host at CTRL+0x98. Privileges /
  laws: `MenuWidget_HandleIndexedMessageHostMessage` 0x02135bf0 (ov007),
  +0x84 variant, +0x85 count, +0x86 cursor, +0x88 indices (five privileges
  1, 6, 11, 16, 54; one law 10). Loot: `ItemSelect_HandleWindowEvent` with
  its tabs at +0x374 / +0x376 / +0x378 as ItemSelectWindowRuntime.c reads
  them (categories 2 and 5, items 477 and 565).
- The clan card's talent bytes (save +0x2664) are in the card's row order:
  04 03 03 05 against Negotiation, Aptitude, Teamwork, Adaptability.
- Territory (scene 6, mode 6): roots `WorldMapMini_HandleBaseWindowMessage`,
  `_HandleAreaMapMessage`, `_HandleAreaInfoWindowMessage`; ST+0x5d4 is
  54000 + the holder of SEL (54014 for Targ Wood's holder 14); the cursor
  slot's +0x40/+0x44 are DS pixels.

One-screen views still to design after round 4 (below): airship line
travel (ship mode aborts natively, round 3), the dispatch EXP cards on a
fixture, the dispatch formation's tile placement by pointer.

Whole-RAM parity (onescreen_goldens.sh), 2026-12-01: two --screens ds /
wide differences predate this round and are not the travel, clan or pub
views'. clan-subs: two bytes at 0x021dde18 differ from frame 5560 (back
from Loot); the same with the clan view's match forced to 0 and with the
fed1d5b07 binary. The quest movie (pub row): 400 bytes from 0x021f7450 by
physical frame 45000 (equal at 41100), 2741 by 50200; the same with the
travel view's match forced to 0, and the fed1d5b07 binary's wide RAM equals
this branch's at 50200, 51360 and 51740. onescreen_check.sh's RAM peeks,
DS shots and saves are unaffected. Round 3's baseline (1a3d4eb97) differs
elsewhere: 3 bytes at 0x021dc3b8 (pub 51320, 51360; 50200 equal) and 2 at
0x021dde18 / 0x021df218 (clan-subs 5560-5980); the camoa fixture shows the
same bytes (0x021dc3b8 or 0x021dc578, 0x021dde18). The integrator reports
the cause as game code reading locals it never sets
(UiWindow_StartChoiceRequest), left different on the native host stack per
mode; a fix is being verified on agent/onescreen, not on this branch.

## Run-time checks, round 3 (2026-12-01: pub lists, clan Quest List and Clan Primer, in-between frames)

Fixture "camoa" (tools/native/onescreen/fixtures.tsv; script
clan/camoa.script, 10 writes, all the bazaar receipt replay's): Camoa's
pub, the clan-trial tutorial, the trials, a rumor, accepting quest 2, then
the clan menu's Quest List and Clan Primer, which the accepted quest and
the read rumor enable. RAM dumps of it (port/tests/travel_reader_test.sh,
`build/native/onescreen/reader-dumps/camoa`) and registry walks of its
frames; physical frames below.

- Talent names: pub_clan layout 2 elements 0x80, 0x83, 0x84, 0x85 carry
  palette 11, 0, 0, 0 in the file. The requirements page always fills four
  rows (MenuWidget_BuildEntryGroupDisplayData.c:57-68) and sets each name's
  palette to 0xb when the quest requires the talent, else 8
  (ov007/MenuWidget_UpdateEntryGroupDisplay.c:52-60; the rows' palette
  targets, ov007/MenuWidgetDisplayRecordData.c:83-88). With 8 the four
  names on the camoa fixture's requirements page (8450, quest 2, no
  talent asked) have the DS's text pixel counts (887 and 405 of its two
  text colours, each channel 4 lower: the canvas's 5-to-8-bit expansion).
  The clan card and the result popup have no such element on the DS (the
  card is BG tiles); they draw the four with 8, a choice.
- List selection host (MenuWidgetListSelectionHost): +0x84 preset, +0x85
  view, +0x86 view count, +0xa8 workspace; the pub's at WIN+0xd0, the clan
  menu's at CTRL+0x98, so one reader serves both. Presets 0, 4, 5 hold u8
  ids (ov007/MenuWidget_CopyListSelectionSnapshot.c:23-32): rumors (record
  type 0, rows 8000 + id) and notices (type 7, 10000 + id, element 0x17
  shown while flag 0x204 + id is clear, element 0x16 styled from table 14's
  category, ov007/MenuWidget_DrawIndexedMessageImageRow.c:15-25,
  ov007/MenuWidgetVisibilityPresets.c:26-36). Sort view = the preset's
  view under +0x85 (ov007/MenuWidgetListPresets.c:8-15); trials (preset 3)
  have none. 5450: 21 rumors, the first 8000. Header art per record type:
  gMenuWidgetListImagePresets (ov007/MenuWidgetVisibilityPresets.c:39-50),
  element 0x0e rect 12 (FEE), 0x46 (CP, trials, 4950) or hidden.
- Composite (sheet): +0x84 the content selector (0 rumor, 7 notice, 6 a
  trial, ...; ov007/MenuWidget_ConfigureCompositeMenu.c:33), +0x86 id. A
  rumor or notice has one page; its text is the content lists' string
  segments (up to 0x40, +0x1d6 count) shown in the string list (+0x3e4, a
  UiList: +0xa6 first row shown; +0x3f4 rows shown, 8). 5650: rumor 0,
  eight rows. The trial sheet adds `MenuWidget_HandleHitRegionMessage`
  (0x0213c0d4) as a root (5050).
- Pub flow states seen: 0x14 with `MenuWidget_HandleMessageRequestHostMessage`
  (0x0213d3dc) up: the tutorial's lines, over the room (4100) or over the
  list (4750, list host still at WIN+0xd0; TEF:225-238); 8 with the list
  host made (its first frame, 5112 and 5476 of the exploration runs); 11
  with only the flow's root up for a frame (5012, the composite not shown
  yet) and 13 with the composite hidden (5111). With WIN == 0 and no root
  up the room is loading or gone (3750, 7300).
- Clan flow: CTRL == 0 while entering (7757-7835), state 1 with nothing
  shown (7836-7839), 5 with the choice host closing (8153, 8923),
  7 with the choice host still up on the list's first frame (8155), 9
  before the composite registers (8312), 8 with only the flow's root while
  a list closes (8611, 9161, 9411), 11 with the composite closing (8505).
  Lists in 6-8, sheets in 9-11 and 18-20 (CLF:308-340). Accepting quest 2
  sets its state 3 (save byte 0x13 at 8250), which enables row 0 (filter 0x2100 bit 0x100:
  MenuWidgetEntryFilteringRuntime.c:203-227); reading a rumor sets flag
  0x184 + id (rumor 0 here), which enables row 3
  (MenuWidget_GetTextContentState.c:12; flag set for rumor 0 at 8250).
- Not exercised by any fixture: a notice row (Clan Primer's notices tab is
  empty, the pub's Notices was not opened), a talent name in palette 0xb,
  a sheet scrolled past its first row, the Dispatched tab's dispatch icon
  (element 0x13, not drawn by the view).
- Map: with the map built and no root shown at all the DS screens are
  black: WorldMap_Init before it shows its roots and the fade before
  WorldMap_Exit (smoke movie 39766-39796 and 40618-40632; camoa 7310;
  receipt route 3727-3744). These were the quest movie's world map (154)
  and area map (97) stock-layout frames: five map entries of about 30
  frames and five exits of about 20 (FFTA2_UI_TRACE of the baseline run).
- Pub entry and exit frames (scene 2 submode 4, WIN == 0, overlay 7 not
  yet loaded at 3752) were the quest movie's 200 quest-list stock-layout
  frames (48891-48940, 53492-53540, 53940-53995, 54479-54527). The 7
  pass-through ones (51347, 51384-51388, 52168) were not dumped; that they
  are states 11 / 13 is inferred from the receipt route, not established.
- Dispatch EXP cards: the result sequence's EXP panel (SEQ+0xb0) is the
  battle's UiObj 0xb4 (remaining.md section 3); the map view reads it with
  the battle reader and draws the battle's sheet. Not reached by any
  fixture: drawn from code reading only.
- Dispatch party: reached with one more write (talents save +0x2664 =
  99 x4, 0x0212d704 at 2290) on the camoa route: Komodo Departure (quest
  481, record type 2 with +0x2a set) offers Yes / Dispatch / No, then the
  dispatch tutorial and the party screen (unit carousel on the top screen,
  destination and slots below). Designed with a fixture in round 4.
- Airship: writing 0x0212ef09 = 1 at 2290 (before WorldMap_Init, about
  2796) reaches ship mode, and the native binary then aborts in both
  --screens ds and wide between 2800 and 2900: `__stack_chk_fail` in
  WorldMap_HandleAirLineMessage. Its draw parameters
  (`AirLineQuadDrawParametersPrefixView`,
  ov003/WorldMap_HandleAirLineMessage.c:5-9) are 0x1e bytes and :43 fills
  0x20, two bytes past them on the native stack. src/ is not changed here,
  so ship mode is not reachable natively.
- Map effect sprites (c_all_worldmap.efx, ffta2efx.py records 604.1): the
  slot's effect index is the sequence resource index
  (EfxCommon_CreateInstanceHandle.c:52-55; the handle table
  `gEfxCommonFirstHandleKey` 0x02127d0c, symbols.txt:7778, byte +0xc).
  Cursor: index 4 sequence 1 (ov003/WorldMap_Init.c:294-295) -> sequence 4
  initial command 2 -> entry 4/2/1 node 17 element 17 -> sprite 5, no
  sprite sequence (element +0x12c flags 0x803, +0x130 5, +0x131 0).
  Marker: index 1 (0x10 in ship mode); sequence 1 reads "selectors [0, 2,
  3, 4, 5, 6, 7, 8, 9, 0, 10]"; commands 2-8 each hold a kind-2 entry that
  releases the other commands (op 8) and a kind-1 entry activating one
  node and element (1/2/1 node 2 element 2 .. 1/5/1 node 5 element 5,
  1/6/1 node 7 element 6, 1/7/1 node 6 element 7; later entries not read). The
  sprite element's live frame is its playback entry at +0x259
  (include/efx_element.h:156-177), written as it draws
  (Efx_GetSpriteSequenceEntryForPlaybackState.c:28-29). Where it stops:
  ffta2efx.py keeps only each sprite frame record's flags and texture
  index (tools/ffta2efx.py:141; the vertex and UV fields are covered, not
  kept), so the frame rectangles are not decoded by a committed tool; the
  effect ticks per displayed frame and the projection from the slot's
  matrix to map pixels are not established. Round 4 below establishes
  both and draws them.

Layout-check counts before / after this round are in the round's report,
not kept here.

## Run-time checks, round 4 (2026-12-01: dispatch party, Quest Report, map effect sprites)

Fixtures "dispatch" and "clan-report" (tools/native/onescreen/fixtures.tsv;
clan/dispatch.script is the camoa route with the talents write,
clan/report.script the clan-menu route) and the travel fixture's dumps.
Readers: port/ui/read_dispatch.c, read_report.c, read_mapfx.c, efx_art.c;
checks in port/tests/travel_reader_test.c. Physical frames below.

Dispatch party (`gClanPubWindow` W, include/clan_pub.h:161-193):

- States seen (W+0x7c): 13 tutorial lines over the destination list
  (7200-7900, 8500), 5 the list (7500, 8600), 3 the formation (8100-8350),
  6 a question or line (8700-8950). W is a registered root with
  `ClanPub_HandleMessage` (0x02135158); after the last line (9050) it is
  gone and view_pub holds the frame. Entry i at W+0xcc+0x7c*i: prefix +0
  quest 481, +2 area offset (4004 The Bisga Greenlands), +3 party size 6,
  +4 units, +5 lead code, +8 Unit* slots (slot 0 the lead; 8600: Hiero
  0x0212b23c, Dakote 0x0212b358); slot evaluations at +0x20 + 0xc*j (+0xb
  code), +0x78 resultCode (ClanPub_BuildEntryEvaluationSummary.c:39,
  :74-105).
- The destination list is the content lists at W+0x2c8: their preview
  UiList (+0x3f0) gives the row, the attached text row (+0x3fc) is the
  Dispatch row (17168) and lists +0x2ec bit 2 its focus
  (MenuWidget_HandleListFocusInput.c:30-110). After the party is confirmed
  the focus is on Dispatch (8600).
- The formation (state 3) is a battle script
  (ScriptBuiltin_WaitForClanPubEntrySelectionAndCopySlots.c:15-24) over the
  sub display's unit strip in mode 2 (0x02130be6; mode 1 is the battle's
  deployment): read_battle.c's deployment reader takes the mode
  (`battle_read_dispatch_strip`): five candidates, the selected one, the
  placed marks, and the script's panels 9180, 9181, 9162, 9018, 9182. The
  strip stays in mode 2 over the list too (8600). The members placed on
  the formation are in the battle's slot buffer until confirmed
  (ClanPub_CopyWorkingEntrySlots), not in W: the view shows them by the
  strip's placed marks.
- The success estimate: the game shows no number or grade. The lead's
  evaluation code (prefix +5) picks the lead's preview animation (0 -> 0x19,
  1 -> 1, else 4; MenuWidget_GetUnitPreviewAnimationId,
  ClanPubWindow.c:610-620), drawn by the 3D layer at the list row; that
  layer stays in the view's backdrop (behind the destination panel). With
  the talents at 99 the fixture's party still reads lead code 2, member
  code 3, result 4 (8600): what those codes mean for the outcome is not
  established, and the view adds no rating of its own.
- Design (port/ui/view_dispatch.c, registered ahead of the clan and pub
  views): the game's 3D full-bleed; Navigate the quest and each
  destination (area, the lead's unit picture, "Lv." art and level, name, or
  17059; the size as the row's own indicator art, pub_clan layout 0x11
  elements 0x1a-0x1f, rect 0x44 filled / 0x45 empty), the Dispatch row,
  and the other members; Detail the clan card, or in the formation the
  candidates (picture, name, job, level, HP, placed mark); the formation
  header (layout 0x10's DISPATCH art, n/m, area). Controls: a row click
  moves the list (Up / Down, Up on the first row or Down on the last
  focuses Dispatch) and a second click presses A; a candidate click presses
  R until the strip selects it (MenuGraphicsUnitStripModeRuntime.c:529-533;
  pointer replay dispatch-pointer.lines); the formation's live panels are
  the hints with their own keys (inline icon, as view_battle reads them).
  The tiles take the d-pad only: clicking a tile is not designed.

Quest Report (clan menu row 1; the grid GRID = CTRL+0xa0, kind 10,
include/menu_widget_grid.h:119-171):

- Open while the model is row 1 / kind 3 and CTRL+0x7c is 12-17. The grid's
  roots register only when it is ready (GRID+0x80 bit 0): at 5205 (state
  14, not ready) the DS still shows the menu's wallpaper; the view holds
  the frame. States 16 and 17 swap the bottom strip, not details; a
  quest's details are the composite in states 0x12-0x14 with the grid
  still up (5720, state 0x13), which view_pub's clan sheet now accepts
  (read_pub.c clan_sheet_roots) and titles 17072.
- Cells: GRID+0x88 + 4 * (col + 20 * row) {u16 quest, u8 neighbour mask, u8
  flags: bits 0-3 display code (8, 4, 5, 3, 9 = variants 1-5, 11 empty),
  bit 5 flag 0x2e0 + quest, bit 6 repeatable}; +0x704 selected cell. The
  fixture's one quest (1, Stranger in the Woods) is code 9 (completed)
  with bit 5 set at cell 0 (5250). The item list (GRID+0x710): +0x84
  quest, +0x86 rows, rows of {u16 message 11000 + item, u16 item, u8, u8}
  (5250: 11477 / 477, 11565 / 565). Y opens the Help line (a message
  request, GRID+0x728; 5350).
- Design (view_clan.c, "Quest Report"): the clan parchment; the grid in a
  352 x 312 window centred on the selected cell over quest_report layout 0
  (its backdrop element 1 left out), layout 7's tiles, each cell's
  connectors, icon (rect and palette by variant, repeatable rects) and flag
  mark (MenuWidget_DrawMaskedIconListItem.c:38-93), the cell frame (layout
  9) under the icon (the DS shows the icon inside it) and the sword cursor
  (layout 8; its bob is not drawn); the card, and under it the selected
  quest's strip (variant stamp, name, rank, rewards with item icons). A cell
  click steps the d-pad to it and A on the selected one (pointer replay
  clan-report-pointer.lines). Connectors and quests in other variants
  are drawn from code reading: the fixture has one quest.

Map effect sprites (c_all_worldmap.efx, tools/ffta2efx.py now keeps each
sprite frame's vertices, UVs and colour; `ffta2efx.py frames 604.1`):

- From a slot to its art: the slot's handle (+0x10) in
  `gEfxCommonFirstHandleKey` 0x02127d0c (32 x {handle, -, instance, -},
  EfxCommon_FindHandleEntry.c), the instance's nodes from +0x8c (its node
  context at +0x88, EfxInstanceResourceRuntime.c:188; EfxNodeContext +4
  head), each node's active elements (+0xf8, next +0x18), sprite elements
  (kind 2) with resource +0x130 sprite and +0x131 sequence, +0x259 the
  sequence entry, +0x238 the local draw position. Travel fixture, 3400:
  the cursor slot's element draws sprite 5 (no sequence; resource flags
  0x803: the frame from the tick, clamped to its one frame), the marker's
  sprite 1 through sequence 7 at entry 1 (frame 19).
- Geometry: a slot's matrix translation is its screen position / 100
  (3400: cursor map 194,187 less scroll 48,106 = 1.46, -0.81), and a frame's
  quad spans its texels at 1/100 unit each (sprite 5: 0.16 units, 16
  texels), so one texel is one pixel, the quad origin (vertex 0, 0) on the
  slot point plus the element's draw position (y up). Against the DS shot
  of 3400 the marker's frame 18 at that point matches 280 of its 320
  opaque pixels and frame 19 62: the DS picture shows the frame drawn on
  the previous frame (the 3D engine's one-frame latency), as entry 0 is
  frame 18. The cursor matches best 2 pixels up (164 of 242; its draw
  position y was 51/4096 units, about 1.2 pixels, at the dump).
- Design (view_travel.c `draw_effects`): the cursor, the party marker and,
  on the world map, the listed place slots (MAP+0x254, count +0x2d4;
  WorldMap_CreateEffectList.c: flags 0x63a-0x653 set, effect 12), in the
  area view the area and node-state slots (MAP+0x1c4, +0x204), all from
  RAM each frame with the game's own frames, replacing the
  com_swordcursor stand-in (kept only when no sprite reads). Not applied:
  the element's own flip (+0x256), rotation and scale curves, colour
  modulation and the slots' zoom scale (+0x44) during the area zoom; the
  native view shows the current RAM state, one frame ahead of the DS's 3D
  picture. Place and node marker art is drawn from the same chain but no
  fixture frame was compared against the DS.


Pub click delay: the pub menu (an Obj list window) is drawn from quest
movie count 47100 but takes input only from about 47130 (lifecycle 4 and
current, Obj_UpdateListWindow.c:88-138); textwin_pointer dropped a row
click before that. A click on a list window's row while it opens now
waits up to 90 frames for it (port/ui/textwin.c `OPENING_GRACE`), so the
click at 47100 opens the Quest Roster (pointer replay
pub-early-pointer.lines). A run of that replay without the change was not
made; the integrator's retime of pub-pointer.lines (9be199d56) records the
drop.

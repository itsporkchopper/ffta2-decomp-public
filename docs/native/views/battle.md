# Battle view: per-sub-state inventory

What a native one-screen battle HUD (640x360, drawn over the widened 3D
battlefield) needs to redraw the battle UI from RAM reads and to drive it
with injected DS input. Same form as shop.md. Paths are `src/main/` unless
a module is named; `symbols.txt` is `config/usa/arm9/symbols.txt`. Keys and
touch flags: shop.md header. X 0x400 and Y 0x800 come from the 0x027fffa8
word (Pad.c:40); the names are GBATEK's, not proven in C. Rows marked
"code reading" were not checked at run time. "Engine" is stated where
established; which physical DS screen a UiObj or Obj window lands on per
scene is not (windows.md section 2 end).

## RAM anchors

| name | address / path | type | evidence |
|---|---|---|---|
| CTX | `gBattleControl` 0x02129a74 (symbols.txt:7936) +0 = BattleContext*, 0 outside battle | ptr | include/battle_context.h:69-70; Battle_GetContext.c:3-6 |
| CTX+0xc918 | currentUnit (Unit*, 0 = none) | ptr | include/battle_context.h:205; Battle_GetContextUnit.c:7 |
| CTX+0xc91c | current action list, != 0 while an action resolves and presents | ptr | include/battle_context.h:206; ScriptBuiltin_RunUnitCommandLoop.c:421, :494, :518-519 |
| CTX+0xc92c | queued AI commands (BattleActionCommand list) | ptr | Battle_SelectUnitCommand.c:40, :52 |
| CTX+0xc930 | bit 0 unit selection on, bit 1 cursor-height window on, bit 3 law broken this turn (doc) | u32 | Battle_SetUnitSelectionEnabled.c:6-8; Battle_EnableCursorHeightWindow.c:5; docs/mechanics/law.md (doc) |
| CTX+0xc938 | cursor height, tile height*16 (minus slope*8) | s32 | Battle_UpdateRuntimeTask.c:35-50 |
| CTX+0xc380 | unitOrder[0x18] Unit* (actorManager +0x25c8) | ptr[] | include/unit_actor.h:330-331; Battle_RebuildUnitOrderList.c:11-17 |
| SLOTS | `gSecondarySaveBlock` 0x02129aa0 + 4: 18 BattleSlot x 0x48, +0 Unit* (0 = free) | | SaveDataBlocks.c:4; include/battle_slot.h:19-25; BattleSlot_GetArray.c:3-5 |
| CTRLW | `gSecondarySaveBlock` +0 control word: bit 8 law broken this battle, bit 11 start banner shown, bit 12 start text shown, bit 13 privilege shown; bits 11-12 stay set all battle | u32 | include/save_data.h:224-253; EventScriptSceneModeSequence.c:158, :165; EventScript_ResetSavedSceneRuntimeState.c:19-20 |
| MODE | scene mode byte 0x0212ee26 (`gEventScriptSceneTransitionAndResourceStateStorage` 0x0212ee1e + 8, symbols.txt:7995) | u8 | include/event_script_scene_state.h:6-15; EventScript_OpBeginSceneModeSequence.c:14 |
| OUTCOME | 0x0212ef07 = `gEventScriptState` (symbols.txt:8005) +0x37 sceneCheckResult: 0 none, 1 victory, 2 defeat | u8 | include/event_script_runtime_state.h:26-49; EventScript_ApplySceneUnitCountAndFlagChecks.c:12-38 |
| CURSOR | `gMapCursorCoreState` 0x0212f014 (symbols.txt:8023): +0 mode, +3 suspended, +4 enabled, +6/+8 tile x/y (s8) | | MapCursorCoreState.c:5-26, :119-123; MapCursor_HandleTileInput.c:182-184 |
| HOST | `gBattleMenuChoiceHost` 0x021310fc (symbols.txt:8152): command-menu host (0x7e8 heap object), 0 = no menu | ptr | BattleMenuChoiceRuntime.c:1193, :1373, :1388-1397 |
| RESULT | `gBattleMenuChoiceResult` 0x0213110c (symbols.txt:8155): +0 code or ability id, +4 entry, +8 choiceCode, +0xc value; kept until the next host init | 16 B | BattleMenuChoiceRuntime.c:1212, :1224, :1359-1361 |
| RETAINED | 0x02131104 (symbols.txt:8154): +0 last ability id, +4 type-2 root ability (list title) | | BattleMenuChoiceRuntime.c:16-20, :313, :841-846 |
| UWIN | `gBattleFirstUnitWindowSelectionDescriptor` 0x021298b0 (symbols.txt:7897): 2 x 0x10, window 0 actor/cursor, window 1 target | | BattleUnitWindowSelection.c:10-29 |
| FACEWIN | `gUiWindowSharedUnitFaceTextWindowsStorage[2][2]` 0x02131690 (symbols.txt:8189): +0x7c id, +0x80 unit, +0x84 state, +0x85 variant, +0x86 message id | UiObj* | UiWindow_CreateSharedWindows.c:26-28; UiWindowUnitFaceText.c:41-47 |
| PCT | `gUiWindows` 0x02131644 (symbols.txt:8187) +0x20 = 0x02131664: forecast window (UiObj 0x84) | ptr | UiWindow_SetPercentAndValue.c:11; UiWindow_CreateSharedWindows.c:36 |
| WINSLOTS | `gUiWindows`+4n: [0] quest title, [2] unit summary, [5] text-panel ctx 0x02131658, [11] game over, [12] battle clear, [13] timed battle start, [14] privilege pick, [15] law text, [16] start banner | ptr | UiWindowSequenceCreation.c:30-198; UiWindow_CreateUnitSummary.c:2, :9 |
| HITS0 | `gHitRectsIndexedStorage`[0] 0x02131198 (symbols.txt:8167); registry `gHitRectRegistry` 0x02131178 (symbols.txt:8166), 8 ptrs | HitRectSet | TouchHitRectRuntime.c:151-157, :255-266 |
| HELPWIN | 0x0211e0f4 (symbols.txt:7435): help Obj window id, -1 = none | s32 | HelpWindowRuntime.c:4-10, :99-127 |
| SUBSTATE | 0x02130188 = sub-display control (0x02130174 + 4) +0x10 subDisplayState | s32 | MenuGraphics_UpdateSubDisplayTransitionState.c:30-33; include/menu_graphics_sub_display_transition.h:13-32 |
| SUBTEXT | 0x0211d2ac: {lower = privilege, +4, +8 upper = law, +0xc message line}; TextObject ids, -1 = none | s32[4] | include/menu_graphics_sub_display_text.h:7-12; MenuGraphics_UpdateSubDisplayTransitionState.c:35-37 |
| STRIP | 0x02130510 (symbols.txt:8077): slots[9] x 0x30, centre slot 4 = 0x021305d0 | | include/menu_graphics_unit_strip_slot.h:6-25; include/menu_graphics_unit_strip_storage.h:13-28 |
| STRIPDEPLOY | STRIP +0x6d6 = 0x02130be6 display mode (1 deployment); collected units 0x02130c04 (`gMenuGraphicsCollectedUnitStripUnits`, symbols.txt) [24], marked flags 0x02130c64 bit 0, count 0x02130c7c; strip state 0x021306c0; requested unit 0x021301c8 (`gMenuGraphicsSubDisplayTransitionOffsetX` +0x54) | | offsets from include/menu_graphics_unit_strip_selection.h and _presentation.h (compiled for ARM); MenuGraphics_FindNextUnmarkedUnitStripUnit.c; MenuGraphics_GetSelectedUnit.c:4-11 |
| GROWTH | `gUiWindowEntryUnitGrowthResultsFlowObject` 0x02131ce8 (symbols.txt:8289) | ptr | UiWindowEntryResultFlowRuntime.c:322, :345, :422-445 |
| LAWPRES | `gBattleVisualUnitPresentationTask` 0x02131b50 (symbols.txt:8241): law-violation presentation | ptr | BattleVisualPresentationAudioTasks.c:37, :47 |
| LAYOUT | `gUiWindowSharedStatusLayoutResource` 0x0212f28c (symbols.txt:8047): loaded `bt_status` DSL | ptr | EventScript_UpdateTask.c:247, :271; EventScriptResourceNames.c |

Unit fields (include/unit.h:36-78, Unit_GetProperty.c:3-62): +0x06 job
(unitType), +0x0a flags (bit 0 enemy side, bit 2 guest), +0x0c name message
(bit 15 masked off by property 9; not a custom-name flag, Unit_InitRecord.c:46-57),
+0x1a level, +0x1b EXP, +0x28 status bit array (73 bits; KO = bit 1),
+0x34/+0x36 HP/max, +0x38/+0x3a MP/max. BattleSlot (include/battle_slot.h:24-60):
+0x08/+0x09 tile x/y, +0x0a facing (encoding not established), +0x12
readiness (ready at >= 100, Battle_IsUnitOrderEntryReady.c:11-13). Slot
+0x04 is not live HP. Compact records (flags 0x40) hold only 0x14 bytes.

## 1. Sub-states

All rows assume CTX != 0 unless they say otherwise. MapCursor modes:
0 hidden, 1 d-pad/touch moves the tile, 3 pan only, 4 drawn with input
ignored (MapCursor_Update.c:16-25).

| sub-state | RAM condition | evidence |
|---|---|---|
| Quest title | WINSLOTS[0] != 0 (MODE 3) | UiWindowSequenceCreation.c:30-41; EventScriptSceneModeSequence.c:150 |
| Start banner | WINSLOTS[16] 0x02131684 != 0 (MODE 4) | UiWindow_HandleBattleStartBannerSequenceMessage.c:5, :25, :56 |
| Law announcement (also the law replay) | WINSLOTS[15] 0x02131680 != 0 (MODE 5) | UiWindow_HandleBattleStartTextSequenceMessage.c:5, :32, :63 |
| Privilege pick | WINSLOTS[14] 0x0213167c != 0 (MODE 6) | UiWindow_HandleMessageIndexSelectionMessage.c:33, :80 |
| Timed battle start (the banner after the intro texts) | WINSLOTS[13] 0x02131678 != 0 | UiWindow_HandleTimedBattleStartSequenceMessage.c:14, :35, :66 |
| Banner waiting for input | the sequence object's current command (+0xa2 index into +0x9c, 8-byte commands) is type 6: completes on the operand's keys (3 = A or B) or a touch release | UiSequence_ProcessCommands.c (struct prefix, case 6); UiWindow_BuildBattleStartBannerSequence.c:57; UiWindow_BuildBattleClearSequence.c:64 |
| Deployment (party pick) | STRIPDEPLOY mode 1 and SUBSTATE 7 (as port/runtime/deployment_cycle.c's picker test, without its strip-idle check); run time: second battle of the quest movie, physical 59761-60544 | deployment_cycle.c:28-37; quest movie trace |
| Battle running (script owns it) | MODE == 2 | EventScript_UpdateTask.c:158-175 |
| Free cursor / map look | not established: the script drives it (builtins 0x103/0x104/0x116/0x152). Code-reading guess: CTX+0xc930 bit 0, CURSOR mode 1, HOST == 0, no panel 3, CTX+0xc91c == 0 | Battle_SelectUnitCommand.c:83-87; ScriptBuiltin_RunUnitCommandLoop.c:150-151 |
| Command menu (any list) | HOST != 0; taking input when HOST+0x7e0 bit 15; CURSOR mode 4; list type = HOST+0x7e0 bits 8-14 (0 root, 1 action list, 2 ability rows, 3/4 item-throw lists, 5/6 paired-ability lists, 7-12 others) | include/battle_menu_choice.h:123-137; BattleMenuChoiceRuntime.c:1201, :1336, :1354; Battle_SelectUnitCommand.c:31 |
| Help window over the menu | HELPWIN != -1 | HelpWindowRuntime.c:99-102 |
| Movement target | code reading: CURSOR mode 1, HOST == 0, text panel 3 (0x23de) shown, RESULT+0 == 0x10000003 (move command). It publishes RESULT and the host is destroyed (HOST = 0) without recreation; RESULT persists until the next host init. Panel 3 alone does not discriminate | Battle_RunUnitMovementSelection.c:115-116; Battle_RunAbilityTargetTileSelection.c:56; BattleMenuChoiceRuntime.c:766-773, :1359-1375, :1212 |
| Ability target tile | code reading: CURSOR mode 1, HOST == 0, panel 3 shown, RESULT+0 = ability id (< 0x10000000). Calc-runtime refcount (CTX+0xc4b2) is not usable: refcounted by 8 call sites incl. the AI | Battle_RunAbilityTargetSelection.c:64; BattleCalc_AcquireRuntime.c:12-13; BattleUnitAiRuntime.c:156 |
| Forecast / confirm | PCT phase (+0x7c) in {3, 4}; HITS0 in the registry with flag-0x10 rects; CURSOR mode 4. Window 1 of UWIN holds the target slot | Battle_RunAbilityTargetConfirmation.c:137, :155-176, :292; UiWindow_HandlePercentAndValueMessage.c:56-67 |
| Action execution | CTX+0xc91c != 0 (resolve only: CTX+0xc458 bit 0) | ScriptBuiltin_RunUnitCommandLoop.c:421-519; Battle_SetUnitActionOrTransitionFlag.c:6 |
| Enemy / AI turn | CTX+0xc918 automatic: flags & 5, or status bits 0x1e/0x1d/0xa. Deciding: word 0x02131168 != 0 (symbols.txt:8163). Executing queued: CTX+0xc92c != 0 | Battle_UsesAutomaticUnitCommandInput.c:5-16; BattleUnitAiRuntime.c:250, :281-285 |
| Unit item summary | WINSLOTS[2] 0x0213164c != 0 | BattleVisual_RunMessageAndUnitSummaryList.c:32-50 |
| Config scene menu | scene task slot 18, 0x0212ee74 != 0 | include/scene_runtime_tasks.h:25; Scene_StartMenuTaskIfAbsent.c:9-10 |
| Party / unit menu (full status) | scene task slot 17, 0x0212ee70 != 0; 0x0212ee9c +0 mode 3 unit, 7 item list | PartyMenuSceneTasks.c:3-7, :121-139 |
| Law violation presentation | LAWPRES != 0 and task+8 bit 0 == 0 (bit 0 = replay without Law_Ihan, MODE 13) | BattleVisualPresentationAudioTasks.c:9-13, :47-48; EventScriptSceneModeSequence.c:200-206 |
| Battle clear banner | WINSLOTS[12] 0x02131674 != 0 (MODE 7); variant window+0xb4 = 0 iff OUTCOME == 1 | UiWindow_HandleBattleClearSequenceMessage.c:14-23, :30 |
| Game over | WINSLOTS[11] 0x02131670 != 0 (MODE 15) | UiWindow_HandleGameOverSequenceMessage.c:14, :32 |
| Results: EXP panel | GROWTH != 0 (MODE 10) and GROWTH+0x88 != 0 | UiWindowEntryResultFlowRuntime.c:34-45, :196, :258-262 |
| Results: loot list | GROWTH+0x8c != 0 | UiWindowEntryResultFlowRuntime.c:223, :272-276 |

Sub-display (MenuGraphics) state, SUBSTATE: 0 off, 1 message line slides
in, 2/3 law text, 4 privilege text, 5 reveal, 6 idle without strip (law
badge), 7 strip active, 8 released for dual-screen 3D, 9 restoring, 10/11
unit view backup/restore, 12/13 setup tasks
(MenuGraphics_UpdateSubDisplayTransitionState.c:100-261;
MenuGraphics_DrawAndAdvanceSubDisplayTransitions.c:70-247). Mapping of
battle phase to 8/9 is not established.

## 2. Elements

### Sub display (MenuGraphics)

| element | drawn by | data | native |
|---|---|---|---|
| message line (objective is not established) | MenuGraphics_CreateSubDisplayMessageText.c:42, at (0x20, 0) | always created: the scene's selected event message record, or 0xbb8 if none (:25-31); record = `gEventResources` 0x0212ef38 +0x14 table, index secondary +0x138c+0x12 | decode the record from the table (MsgGroupEventMessageRuntime.c:388-400), or TextObject +0x11c (windows.md section 0) |
| law text (the forbidden-action line) | MenuGraphics_CreateUpperSubDisplayText.c:21, at (0x28, 0x18) | message 0x36b0 + byte var 0x172 (0x0212d9a6), gated by CTRLW bit 12; not created when CTRLW bit 8 | EventScript_StartSavedSubDisplaySetup.c:11-14; group 14 is unloaded after setup: read ROM `JD_message_14.pak`, or the TextObject |
| law icon | MenuGraphics_DrawAndAdvanceSubDisplayTransitions.c:220-221, :238-239 | fixed sprite, nc.pak entry 5 `lists+0xd`, at (0xec, 0x40), while SUBTEXT upper != -1; per-law icon not established | nc art |
| clan privilege text | MenuGraphics_CreateLowerSubDisplayText.c:21, at (0x28, 0x30) | message 0x3a98 + selected index (`gMainSaveBlock`+0x44 = 0x0212b0e4), gated by CTRLW bit 13; effect byte var 0x171 | EventScript_StartSavedSubDisplaySetup.c:10-12; group 15 unloaded: ROM `JD_message_15.pak` |
| turn-order strip, 9 slots | MenuGraphicsUnitStripDisplayRuntime.c, state 7 | slot +0 unit; init/refresh: slots 4-8 = unitOrder[0..4] | MenuGraphicsUnitStripModeRuntime.c:203-241, :463-496; plain read |
| centre slot (scrolled-to unit: cursor, actor or target) | same | 0x021305d0 = slots[4].unit; equality with the current actor not established | MenuGraphicsUnitStripModeRuntime.c:766-783; BattleUnitWindowSelection.c:77, :103 |
| strip order number, arrows | MenuGraphicsUnitStripDisplayRuntime.c:1299-1312; MenuGraphics_DrawAndAdvanceSubDisplayTransitions.c:229-235 | `selectedOrderPosition` 0x02130bd0 (symbols.txt:8107), 1-20 | plain read (the drawer uses FX_DivS32/ModS32) |
| strip scroll state | | 0x021306c0 (symbols.txt:8085): 1 idle, 2 moving, 4 exit | MenuGraphicsUnitStripModeRuntime.c:270, :443, :1036 |
| per-slot status icons | MenuGraphicsUnitStripDisplayRuntime.c:433, :478-480 | slot +0x10 statusIcons: +0x14 count, +0x15 selected flag | include/unit_actor_status_icon_animation.h:7-18; plain read |
| per-slot sprite (not face.pak) | MenuGraphics_FindUnitSpriteGroup.c:7-10 | atl.pak entry `Unit_GetDataProperty(unit, 0xb3/0xb4) - 1` | MenuGraphics_BeginUnitResourceRead.c:24-29, :58; docs/formats/sprites.md (doc) |
| centre unit: status icon + name | MenuGraphicsUnitStripDisplayRuntime.c:441-472 | icon `UnitActor_GetStatusIconIndex`; name 0x2ee0 + selected flag | getter (below); message table |
| centre unit: job label, level | MenuGraphicsUnitStripDisplayRuntime.c:485-500, :554-561 | unit +0x10 labelMessageId (property 0xc), +0x1a level | plain read |
| centre unit: element/property icons | MenuGraphicsUnitStripDisplayRuntime.c:570-605 | `gMenuGraphicsUnitPropertyIconStates[9]` 0x02130bbc (symbols.txt:8103), valid when 0x02130bc8 == unit | plain read (the builder writes globals) |

### Unit face windows (FACEWIN; window 0 actor/cursor, window 1 target)

FACEWIN[i][j]: the first index i is the layout variant passed at create
(UiWindow_CreateSharedWindows.c:26-28): `bt_status` layout 1 (variant 0)
or 2 (variant 1) (UiWindowUnitFaceText.c:3-4, :22-31, :316-323). Which of
the four objects shows UWIN window 0 or 1 is not established; find the
one with +0x80 set (UiWindow_GetSharedMessageWindowUnit.c:5-12). Window 0 follows the
cursor (Battle_UpdateUnitSelectionFromInput.c:28-36) or the actor
(Battle_SelectUnitCommand.c:36); window 1 is set only in confirmation
(Battle_UpdateAbilityTargetWindowAndCursor.c:18, :36-47).

| element | drawn by (UiWindowUnitFaceText.c) | data | native |
|---|---|---|---|
| name line | :370-377 | +0x86 = UWIN +0 override or property 9 (UiWindow_TryShowUnitMessageWindow.c:63). Window 0 in confirmation: 0xbb8 + ability, 0x235b, or 0x234d + mode; window 1: 0x233d (no reaction) or 0xbb8 + reaction, dim when unlikely | Battle_RunAbilityTargetConfirmation.c:116-124; Battle_UpdateAbilityTargetWindowAndCursor.c:35-44; message table |
| level | :178-179 | unit +0x1a | plain read |
| HP cur/max (rect 10/0x16 when > 999) | :180-214 | unit +0x34/+0x36 | plain read |
| MP cur/max | :222-233 | unit +0x38/+0x3a | plain read |
| vertical gauge (element 0x1e) | :256-280 | BattleSlot property 0x35 `slotPercent`, meaning not established; no HP/MP bar found | BattleSlot_GetProperty.c:23 |
| state icon | :246-255 | unit flags: 4 -> rect 0x1d; 1 and 2 -> rect 0x1c | plain read |
| face | :337-338, :362 | face.pak entry `Unit_GetFaceTextureId` (UnitData 0x4f ally / 0x50 enemy) | Unit_GetFaceTextureId.c:6-10; `art_face` (port/ui/art.c:316-330) |
| job name | not in this window (strip centre only) | | |
| unit shown | UiWindow_GetSharedMessageWindowUnit.c:5-12 | +0x80; or UWIN +8 1-based slot -> SLOTS | plain read |
| height readout | fixed-point window, `bt_status` layout 6 | CTX+0xc938 when CTX+0xc930 bit 1: h/16 and ((h%16)*10)/16 | UiWindow_HandleFixedPointValueMessage.c:41; UiWindow_SetFixedPointValue.c:18-22; plain read |

Terrain type: no field exists, only tile flag bits (docs/formats/map.md:256).
Tile height: `Map_GetTileHeight` (write-free, Map_GetTileHeight.c:6-13).

### Command menu (HOST; Obj list window kind 2, engine A)

List window id = HOST+0x84 (look up in the Obj list, windows.md section 2);
rows +0x88 (ObjListWindowRowData: +0x408 rowItemIds); cursor window
+0x68e; disabled bits HOST+0x7c4 (bit i = byte i>>3, bit i&7); row texts
are TextObjects (windows.md section 0). Placement corner 3, minimum width
0x48 (BattleMenuChoiceRuntime.c:655-720).

| list | rows (message) | disabled when | evidence |
|---|---|---|---|
| root (type 0) | optional tile row 0x234d + tile code or 0x235c + prefix; 0x2335 move row; 0x2336 action row; 0x2337 wait row | tile row: status 0xb/0x20/0xe or flags bit 0 clear. Move row: HOST+0x5ac bit 1 clear, status 0x1f/0x46. Action row: bit 0 clear, save flag 0x32, status 0xb/0x20. Wait row: save flag 0x33, or 0x32 with bit 1. "Already moved/acted" meaning of bits 0/1: script argument, not established | BattleMenuChoiceRuntime.c:95-176 |
| action list (type 1), title 0x2336 | 0xed7 attack row (if UnitData 0x8f == 0); 0x7d0 + unit +0x0e; 0x7d0 + unit +0x0f; 0x826 items row; 0x828 a job-specific row | flag 0x33; empty group; `Unit_HasResettableType`; status 0x21 | BattleMenuChoiceRuntime.c:199-270 |
| ability rows (type 2 etc.) | row i at HOST+0x5c4+8i: u16 ability id (name 0xbb8 + id), u8 +4 MP cost or item count, +5 bits | count 0; +5 bit 4; cost > HOST+0x7da MP (or HP +0x7dc); status 0x1c unless +5 bit 1; equipment 0x87; flag 0x33 | BattleMenuChoiceRuntime.c:285-370; Unit_BuildAbilityRows.c:60-125 |
| MP cost column | right-hand number when +5 bit 2; window secondary TextObjects +0x474 | `Unit_CalculateAbilityCost` (write-free) | BattleMenuChoiceRuntime.c:340-347 |
| item-throw / items (types 3/4) | 9107-9112 categories; items 0x2af8 + id with `Unit_GetAvailableItemCount` | | BattleMenuChoiceRuntime.c:380-570 |
| description line | text request at `gUiWindows`+0x1c (+0x7e index, +0x80+4i) | AbilityDataRecord.helpMessageId when option on, else 0xbb8 + id; message field inside the request not established | BattleMenuChoiceRuntime.c:61-77; UiWindow_ReplaceCurrentTextRequestMessage.c:2-11 |
| Y help window | Obj message window | root 0x9089-0x908b, tile 0x90d3 + code, attack 0x7c37, groups 0x7530 + g, abilities 0x7918 + id; id cached HOST+0x7d8 | BattleMenuChoiceRuntime.c:1027-1071, :1111, :1129 |
| row icons | none set by any builder: not established | | |

### Footer text panels (windows.md text panels; ctx = WINSLOTS[5])

| panel | message | shown | evidence |
|---|---|---|---|
| 0x10 | 0x233b (help button label) | every command list | BattleMenuChoiceRuntime.c:667-670 |
| 0x20 | 0x23a4 = 9124 (config button label) | root only; dimmed unless HOST+0x5ac bit 0 | BattleMenuChoiceRuntime.c:671-676 |
| 3 | 0x23de (cancel button label) | movement and ability tile selection | Battle_RunUnitMovementSelection.c:115; Battle_RunAbilityTargetTileSelection.c:56 |

### Forecast window (PCT, `bt_status` layout 3)

| field | meaning | evidence |
|---|---|---|
| +0x7c phase | 0 never, 3 show begun, 4 shown, 5 hiding, 6 hidden; stays 3 when L/R re-shows an already-shown window, so 3 or 4 = shown (UiObj +0x62 == 3 = fully shown) | UiWindow_HandlePercentAndValueMessage.c:56-67; UiObj_BeginVisibilityTransition.c:23-27, :45-46; include/ui_object.h:38-41 |
| +0x7d hit % | 0xff = no value (rect 0xd glyphs); display clamped to 100; bar element 3 width = w*%/100 | UiWindow_SetPercentAndValue.c:30-59 |
| +0x7e value (s16) | 10000 = rect 0xd x3, 10001 = rect 0xe x3 (no effect); else abs capped 999, minus sign when < 0 | UiWindow_SetPercentAndValue.c:63-96 |
| % / value source | max hit chance over effects; first effect with outcome flags & 0xc | Battle_CalculateAbilityTargetPreview.c:97-121 (writes the slot tile: never call) |
| +0x1c/+0x1e/+0x20/+0x22 | x, y, w, h | UiWindow_GetPercentValueBounds.c:11-14 |
| absent | basic direction mode, zero targets, relocation abilities | Battle_RunAbilityTargetConfirmation.c:139-141 |

DSL dump (`ffta2dsl.py dump baserom.nds bt_status 3`): gauge frame
`bt_win_gauge` rects 4-7, % digits elements 7-9 and value digits 0xb-0xd
(`bt_battle_status` rect 3, number base 3), minus `com_figure` rect 11.

### Results and law events

| element | drawn by | data | evidence |
|---|---|---|---|
| law label / description | resource display node 9; Obj message window 200x56 at y 0x6e | 0x36b0 + idx (group 14); 0xa410 + idx (group 42); idx = window+0xb8 | UiWindow_BuildBattleStartTextSequence.c:45-78; UiWindow_HandleBattleStartTextSequenceMessage.c:25-29 |
| privilege rows | Obj list window | names 0x3a98 + i, descriptions 0xa7f8 + i | UiWindow_HandleMessageIndexSelectionMessage.c:196-231 |
| violation | Law_Ihan effect + Obj prompt 0x90d1 (lose judge protection, privilege negated) | yellow/red cards: no state exists; byte var 0x192 counts violations (cap 100) | BattleVisual_RunUnitPresentationSequence.c:58-128; BattleVisual_RecordUnitPresentationSequenceCompletion.c:14-21 |
| clear banner | UiObj, `battle_clear` elements 0/1 by variant | | UiWindowBattleClearChild.c:47-55 |
| EXP panel | UiObj 0xb4: +0x80 entry, +0x85 base gain, +0x86 count, +0x94+4i cards | | UiWindow_HandleEntryUnitGrowthResultsMessage.c:7-24, :60-65 |
| unit card (`quest_result`, layout 4) | +0x80 unit, +0x87 EXP gain, +0x88 bonus, +0x98 bit 0 top star, bit 1 bonus hidden, bit 2 levelled up; old level only in element 0x22 (live level is post-gain) | gain = base -10%/level above template; bonus = slot prop 0x3b + privilege + byte var 0x194+slot, cap 999 | UiWindow_HandleUnitGrowthResultMessage.c:7-49; UiWindow_ApplyAndDisplayUnitGrowthResults.c:51-77; UiWindow_CalculateEntryUnitGrowthGain.c:8-18 |
| loot list | UiObj 0xa8: +0x85 count (<= 3), +0x86 u16 items[3]; rows 0x2af8 + id | only outcome codes 2/3, no violation | UiWindow_SelectAndRequestItemRewards.c:32-52; UiWindow_PopulateItemRewardRow.c:33; UiWindowEntryResultFlowRuntime.c:199-219 |
| mid-battle loot | Obj prompts 0x9098 item, 0x9099 gil, 0x90e6 ability learned | | BattleVisual_RunMessageAndUnitSummaryList.c:24-31, :62-75 |
| JP/AP, level-up stat deltas | not established in the battle flow | | |
| unit item summary | `bt_serch` layout 0xa: unit +0x80 (level, name, job 0x3e8 + type), page +0x85 0-3 | | UiWindow_UpdateUnitSummary.c:13-20; UiWindowUnitSummaryResourceKeys.c |

Getters checked write-free: `Unit_GetProperty`, `BattleSlot_GetProperty`,
`Unit_GetDataProperty` chain (0 while a table is unloaded),
`Unit_TestFlagSafe`/`BitArray_Test`, `Battle_UsesAutomaticUnitCommandInput`,
`Unit_GetFaceTextureId`, `Unit_CalculateAbilityCost` (table 4 +0x03, byte
var 0x171), `Map_GetTileHeight`, `UiWindow_GetSharedMessageWindowUnit`,
`MenuGraphics_GetSelectedUnit`, `Obj_GetSelectedItemById`,
`HitRects_FindAt`, `HitRects_IsRegistered` (TouchHitRectRuntime.c:188-208,
:255-266), `UiTextPanel_GetBounds` (writes only its out struct,
UiTextPanel_GetBounds.c:21-45). `UnitActor_GetStatusIconIndex` is write-free
but dereferences table 21 without a NULL check for status 0x15
(UnitActorStatusIconKeyedVisualRuntime.c:420-427). Do not call:
`Msg_GetString` and name getters (FX_ModS32 hardware divider,
MsgGroupEventMessageRuntime.c:431), `Battle_CalculateAbilityTargetPreview`
(writes), `MenuGraphics_GetUnitStripUnitByWrappedIndex` (`%`, zero count),
the strip drawer (FX_DivS32), `UiTexture_RequestFaceById` (allocates).

## 3. Text

| text | id | group / index |
|---|---|---|
| ability name, help | 0xbb8 + a, 0x7918 + a | 3 / a, 31 / a |
| ability group name, group help | 0x7d0 + g, 0x7530 + g | 2 / g, 30 / g |
| job name | 1000 + unitType (UnitData 0x4d) | 1 / type (UnitData_GetProperty.c:68-69) |
| status name | 0x2ee0 + bit | 12 / bit |
| item name | 0x2af8 + id | 11 / id |
| law name, law description | 0x36b0 + law, 0xa410 + law | 14 / law, 42 / law |
| privilege name, description | 0x3a98 + i, 0xa7f8 + i | 15 / i, 43 / i |
| move/action/wait rows, help, config and cancel buttons | 0x2335-0x2337, 0x233b, 0x23a4, 0x23de | 9 / 13-15, 19, 124, 182 |
| no-reaction line, mounted-state label | 0x233d, 0x235b | 9 / 21, 51 |
| violation, loot prompts, root help | 0x90d1, 0x9098/0x9099/0x90e6, 0x9089-0x908b | 37 / 73; 16, 17, 94; 1-3 |

Read text without `Msg_GetString`: `gMsgGroups` 0x0212e4e8, 0x2f slots of
**0x20** bytes (MsgGroupStorage, MsgGroupEventMessageRuntime.c:4-14; shop.md
says 0x1c), +4 base id, +0x10 primary table; record i offset = u32 at
table+6+10i (docs/formats/text.md:30-35). Groups 14/15 are unloaded during
battle (MenuGraphicsUnitStripDisplayRuntime.c:1554-1563): read the ROM pak.

## 4. Icons and graphics

| graphic | source | evidence |
|---|---|---|
| unit face | `menu/face_rom/face.pak` entry = face id, texture `face%03d` | UiFaceResourcePaths.c:5-9; UiTexture_FindFaceForUnit.c:7-13; port/ui/art.c:316-330 |
| strip unit sprites | atl.pak, Resource5 `lists[i]` | MenuGraphics_FindUnitSpriteGroup.c:7-10 |
| status icon | ROM table `gUnitActorFirstStatusIconFlag` 0x0211e1f8 {flag, icon, palette}, ends at flag 0x49 | UnitActorStatusIconKeyedVisualRuntime.c:6-10, :414-443 |
| law badge, strip frame/arrows/markers | nc.pak entry 5 (Resource5) | MenuGraphicsUnitStripDisplayRuntime.c:1430 |
| face window, forecast, height window frames and digits | DSL `bt_status` (textures com_signal, bt_battle_status, bt_win_gauge, com_figure) layouts 1/2, 3, 6 | EventScriptResourceNames.c; LAYOUT row |
| clear banner; results cards; item summary | DSL `battle_clear`; `quest_result`; `bt_serch` | UiWindowBattleClearResourceKeys.c; UiWindowEntryResultResourceKeys.c; UiWindowUnitSummaryResourceKeys.c |
| command list frame, cursor | Obj window frame (windows.md) | |
| forecast glyph rects 0xd/0xe | `bt_battle_status`; images not established | |

## 5. Actions (inject as DS input)

| sub-state | input | effect | evidence |
|---|---|---|---|
| command list | Up/Down, touch row (Obj list window) | cursor +0x68e; status 7 confirm, 9 cancel, 6 closed | BattleMenuChoiceRuntime.c:1304-1370 |
| root | A on the move / action / wait rows | RESULT 0x10000003 (SUC returns 0x40000000) / open type 1 / 0x10000004 (returns 0) | BattleMenuChoiceRuntime.c:756-776; Battle_SelectUnitCommand.c:76-95 |
| root | B | closes with 0x10000001 only when HOST+0x5ac bit 2, else error sound | BattleMenuChoiceRuntime.c:942-953 |
| submenus | B | types 1, 2, 4 back one; 3, 5, 7-10 back to type 2 | BattleMenuChoiceRuntime.c:970-996 |
| any list (mask 0x102) | R | close, 0x10000002 | BattleMenuChoiceRuntime.c:937-939, :963 |
| any list | Y or release on panel 0x10 | toggle help window | BattleMenuChoiceRuntime.c:1279-1290 |
| root | X or release on panel 0x20 | if bit 0: 0x10000007 -> 0x4000000 to the script (Config menu by assumption; link not in C); else sound 10 | BattleMenuChoiceRuntime.c:1294-1300; Battle_SelectUnitCommand.c:92-93 |
| move / ability tile | d-pad, touch (one-tile step toward the touch) | move cursor tile | MapCursor_HandleTileInput.c:60-99 |
| move / ability tile | A, or tap on the cursor box | choose tile; out of range = sound 10 | Battle_ApplyTouchConfirmCancel.c:28-34; Battle_RunUnitMovementSelection.c:129-137; Battle_RunAbilityTargetTileSelection.c:72-87 |
| move / ability tile | B, or tap on panel 3 | cancel | Battle_RunUnitMovementSelection.c:123-127; Battle_RunAbilityTargetTileSelection.c:65-71 |
| any cursor phase | L/R | cycle strip units, cursor follows | Battle_UpdateUnitSelectionFromInput.c:43-53 |
| confirm | A, or release inside a flag-0x10 rect (rect 0 = PCT bounds, rect 1 = (0,0x8c)-(0x100,0xc0)) | confirm after the area test | Battle_RunAbilityTargetConfirmation.c:191-198, :257-286; UiWindow_GetTargetConfirmationHitRect.c:6-9 |
| confirm | B, or release outside every rect | back to tile selection; refused (sound 0xa) when RESULT+8 == 4 (the mix ability) | Battle_RunAbilityTargetConfirmation.c:230-256 |
| confirm | R/Right (0x110), L/Left (0x220) | next / previous target (2+ targets) | Battle_RunAbilityTargetConfirmation.c:200-227 |
| intro texts, banners, game over | A, B or touch release | advance (clear banner waits 0x5a/0x3c frames) | UiSequence_ProcessCommands.c:116-142; UiWindow_BuildBattleClearSequence.c:52-56 |
| EXP panel, loot list | A/B or touch release | close | UiWindow_HandleEntryUnitGrowthResultsMessage.c:132-177; UiWindow_UpdateItemRewardList.c:74-79 |
| item summary | B or panel 3; Left/Right page | close; page 0-3 | UiWindow_HandleUnitSummaryMessage.c:86, :105-125 |
| deployment | L / R | scroll the strip one way / the other (the script passes its pad masks to the builtin) | ScriptBuiltin_ScrollUnitStripFromPadMasks.c; deployment_cycle.c (SHOULDER_BUTTONS) |
| deployment | the button panels 9180 Place Unit, 9181 Swap Units, 9017 Begin Battle, 9018 Equip Units (text panels, windows.md section 4) | their icons (inline code 11: 4, 9, 6, 7) show A, R, X and Y on the DS (frame 60450); what each does is the battle script's: X was seen to open the "Proceed with these party members?" prompt (the movie's X at game count 55607, the prompt up at physical 60450) | DS shot; quest movie; icons from 9182 Cancel = 5 (B), 9019 Help = 7 (Y, BattleMenuChoiceRuntime.c:1279-1290), 9124 Config = 6 (X, :1294-1300) |

## 6. Verdict on the existing readers (port/ui/scene.c, redesign native_hud.c / layout_game.c)

| claim | verdict |
|---|---|
| FORECAST_WINDOW 0x02131664 = gUiWindows.percentValueWindow | confirmed (gUiWindows +0x20) |
| forecast phase 3/4 shown, 4 settled | 3 or 4 = shown is right; "4 = settled" is wrong after an L/R target switch (phase stays 3) |
| +0x78 & 4 visible | set at init (include/ui_object.h:100-104); whether hide clears it was not checked, so it is at best a weak test; use the phase |
| ACTOR_SELECTION 0x021298b0, +2 == 2 forecast | name wrong: unit-window descriptor 0. +2 is the text alignment mode; 2 is also written by the command menu (Battle_SetUnitWindowSelectionFromUnit.c:13-16), so it does not discriminate. +0 = 0xbb8 + ability only in confirmation |
| BATTLE_CHOICE_RESULT 0x0213110c, mix ability = +8 == 4 and +0 + 0xbb8 == its name | confirmed: +8 choiceCode 4 (include/ability_data.h:50-55); B refusal at Battle_RunAbilityTargetConfirmation.c:231 |
| CONFIRM_HIT_RECTS 0x02131198 | confirmed: storage 0, flag 0x10; list windows reuse it with flags 1/2, so test registry + flag |
| SUB_OBJECTIVE/LAW/PRIVILEGE 0x0211d2b8/b4/ac | fields right; the message line is always created (0xbb8 fallback), so != -1 does not mean an objective |
| SUB_STRIP_CENTER_UNIT 0x021305d0 | slots[4].unit, the scrolled-to unit, not proven to be the actor |
| SUB_DISPLAY_STATE 0x02130188 == 7 | confirmed: strip active |
| SUB_STRIP_FLAGS 0x02130d74 bit 9 hidden | wrong: "no slot had a sprite last frame", refreshed only in state 7 (include/menu_graphics_unit_strip_control.h:19) |
| MAP_CURSOR 0x0212f014 mode 1/4, +3 == 0, +4 != 0 | fields confirmed; mode 1 covers both move and ability tile, mode 4 covers menu and confirm |
| BATTLE_CHOICES 0x021310fc +0x7e0 & 0x8000 | confirmed: choiceInputActive |
| BATTLE_FLAGS 0x02129aa0 & 0x1800 = intro | wrong name and meaning: secondary-save control word; bits 11-12 stay set all battle. Use WINSLOTS[15]/[16] |
| BATTLE_UNIT_PRESENTATION 0x02131b50, MODE 7/13 = results | wrong: law-violation presentation and clear banner; MODE 13 is the violation replay. Results = MODE 10 / GROWTH |
| MAP_RESULT 0x02131ce4 | world-map entry results only (created at UiWindowEntryResultFlowRuntime.c:410, called from ov003) |
| footer 0x20/0x23a4, 0x10/0x233b | confirmed; 0x23a4 is the config button label (9/124) |
| EVENT_OUTCOME 0x0212ef07 | sceneCheckResult: 1 victory, 2 defeat |

## 7. Checked at run time (quest movie, first battle)

Read from `--ram-dump` captures of tools/native/onescreen fixtures (game
counts under --by-counter with the quest card gates); used by
port/ui/read_battle.c.

| claim | evidence |
|---|---|
| The ability-name banner while aiming is an Obj framed window (kind 1, 256x24 at y 12) whose id is the current text request's +0xf4 (request = `gUiWindows`+0x1c host, +0x80 + 4 x (+0x7e)); the request's +0xd2 held 0xbb8 + the ability | aiming a spell: window 80, request +0xf4 = 0x50, +0xd2 = 0xbf7 |
| Message line = ev_msg record `sceneLoadParameters.selectedMessageRecordIndex` (`gSecondarySaveBlock`+0x138c+0x12, u8) of the `gEventResources`+0x14 table; its 18 bytes end in codes 2 and 1 | the first objective line, index 0 |
| SUBTEXT ids are kind-3 Obj tile-text windows (ids 59 message line, 62 law) | Obj list during the battle |
| Unit +0x0c = 1 (bit 15 set) on the hero: message 1 is the entered name, `gMainSaveBlock` +0x2c (SaveMetadata nameEntryModeZeroText) | unit 0x0212b120 |
| Unit +0x10 (label) is the job name the strip shows (messages 1035 and 1025, two job names) | two party units |
| The root list's rows are Obj list items 2/3/4 at window +0x69c; disabled bits at +0x79c match the dimmed rows | first turn: the move and action rows dimmed |
| Visible UiObj roots in player states: shared texture host, text request host, text panel group, unit face text, fixed-point (height), menu host, text request | registry dumps |

## 8. The one-screen view (port/ui/view_battle.c, read_battle.c)

The view claims every battle frame: UI_SUB_BATTLE, and UI_SUB_RESULTS in
scene 2, whenever CTX or GROWTH is set. Objective, law and privilege
(SUBTEXT ids) and the turn order (CTX+0xc380, atl.pak images) are drawn in
every claimed state, so the HUD never drops out between them.

| sub-state | claimed when | drawn |
|---|---|---|
| MENU | a player unit's HOST list window is open (live while HOST+0x7e0 bit 15 and the window is current; opening and closing lists are drawn without input) | list (TextObject rows, MP column), title, the selected row's help (section 2 help ids), actor card; the gil window over a gil-cost list |
| TILE | player unit, CURSOR mode 1 live, panel 0x23de shown | actor card, unit under the cursor, the ability banner and help, or the move label; a click on the battlefield is a tap there |
| CONFIRM | player unit, CURSOR mode 4, HITS0 flag-0x10 rect, forecast phase 3/4 | actor and target (UWIN 1) cards, forecast with confirm (A) / back (B, not after the mix ability) |
| FREE | a player unit (or no unit) and CURSOR mode 1 live without panel 0x23de | actor card, the unit on the cursor's tile (BattleSlot +8/+9); a click on the battlefield is a tap there |
| FACING | a player unit and BattleContext +0xc920 (directionCursor) set: the facing pick after acting or a direction ability (Battle_RunUnitDirectionSelection.c:58-146, Battle_RunAbilityDirectionSelection.c:80); CURSOR mode 0, panel 0x23de up | actor card, four d-pad buttons (each presses its direction), A Confirm, B Cancel unless the Cancel panel is dimmed (+0x88 bit 18, the selection's cancelEnabled); a click on the battlefield is a tap (Battle_ApplyDirectionTouchInput) |
| DEPLOY | the deployment strip (section 1 "Deployment"), checked first | the roster top-right in place of the turn order (unit pictures, the selected one framed, placed ones marked under them; at most eight, the selected kept in view), the selected unit's card, the unit on the cursor's tile; hints: d-pad Cursor, L Units, and each shown, live button panel (state 2, not dimmed) with its icon's key and its own label, A last; a click on a roster picture presses L, each time the strip is idle (strip state 1; MenuGraphics_RequestUnitStripScroll drops a request otherwise, MenuGraphicsUnitStripModeRuntime.c:520-522), until that unit is selected (gives up after more presses than units; L, scroll 1, steps to the previous unit in a deployment strip, from the first to the last, :594-632); a click on the battlefield is a tap |
| WATCH | anything else in battle: AI and guest turns, actions playing out, menus not built yet, prompts | face windows in state 3/4 as cards, an AI forecast, the banner |
| RESULTS | GROWTH state 2 with the EXP panel built (+0x7c >= 3), or state 4 with the loot list in 3-5 (remaining.md section 3) | a centred sheet: EXP cards (unit picture, name, level, old -> new on a level up, EXP gained, bonus unless hidden, MVP) two by three; or the loot rows as they appear (item icon, name 11000 + id). A or a click closes it when the game takes input |

Over any of them:

| layer | when | drawn |
|---|---|---|
| text windows | any Obj window of kinds 0-2 that is not the player's HOST list or the text-request banner: unit dialogue, notices, the help window (Y), prompts, the law description | port/ui/textwin.h: a window with a face bottom-centre with the portrait (the bottom cards give way), the rest as modals; A / Choose hints and clicks as in the story view; with the help window over a list, the Y hint closes it |
| law card | WINSLOTS[15] (BATTLE_SEQ_LAW), law = window +0xb8 | Forbidden + the law name (14000 + law) over the description (an Obj framed window under a message request); the law name's own display draws outside the UI scope, so the card covers its band (canvas y 125..200 at frame 18260) |
| privilege pick | WINSLOTS[14] (BATTLE_SEQ_PRIVILEGE) | title, list and description Obj windows stacked in one card (the game's top-to-bottom order); the list takes clicks |
| objective banner | WINSLOTS[16] (BATTLE_SEQ_START_BANNER) while its root is visible | an opaque card "Objective" over the record of message 0xfffe (the scene's selected ev_msg record, UiWindow_InitializeResourceRequestDisplay.c:127-129), across the band where the game's banner runs: that banner is a resource display outside the UI scope and still draws in the widened picture (canvas y 125..200, frame 17950), so the card covers it (the law card is opaque for the same reason, frame 18300); A / a click while the sequence waits |
| timed battle start | WINSLOTS[13] (BATTLE_SEQ_TIMED_START) | nothing over it: its banner (Battle_Start_2/3.ebn) is effect art outside the UI scope that stays in the widened picture with the game's UI layer off (frame 18600), under the whole HUD |
| clear banner | WINSLOTS[12] (BATTLE_SEQ_CLEAR) while its root is visible | the `battle_clear` art (layout 0, element 1 for variant 0, 0 for variant 1; UiWindowBattleClearChild.c:47-55) at its DS place in a DS-sized area centred on the canvas, at DS scale; the game's own copy is in the UI scope and is left out (frame 37600); A / a click while the sequence waits |
| number pair | UiWindow_HandleNumberPairMessage root (gUiWindows[10], ScriptBuiltin_CreateTwoNumberWindow): +0x7e first, +0x7d second | "first / second" under the mission box (the game draws only digits; second battle, "1 / 5") |
| the game's UI layer | a visible UiObj root the view does not redraw, or scene task 17/18 (party, config) | `ViewFrame.keep_ui` and `keep_2d`: the game's own windows and art stay in the picture (centred at DS scale), with only the objective and turn order over them; a click is a tap at the DS pixel under it |

Roots the view redraws (read_battle.c `drawn_roots`): section 7's, the
forecast, text panels, resource loads, the numeric (gil) window, message
requests (UiWindow_HandleMessageRequest, a UiObj around an Obj framed
window), the number pair, the results objects (growth flow 0x02100ad8, EXP panel, unit card,
EXP layout child, loot list, loot indicator, loot row), in the law card
the law sequence and its name display (UiWindow_HandleResourceRequestDisplayMessage),
and in the privilege pick UiWindow_HandleChildRequestSequenceMessage,
UiWindow_HandleMessageIndexSelectionMessage and UiWindow_HandleChoiceRequest.
The banners' roots are redrawn too: the start banner sequence and the
timed battle start (with their resource display child), the clear banner
sequence and its child UiWindow_HandleBattleClearSequenceChildMessage
0x020dc998.
Game over (`GameOver.ebn`), the quest title, the unit summary and the party
and config scene tasks are not redrawn either (not seen in the quest
movie): they keep the layer when they appear.

Levels gained on an EXP card: card +0x98 bit 2 says the level rose;
UiWindow_ApplyAndDisplayUnitGrowthResults adds gain + bonus to the unit's
EXP (Unit_AddGrowthProgress: a level per 100, the rest kept), so the levels
are the L with 0 <= EXP + 100 L - (gain + bonus) <= 99, read after the card
applied it (unit +0x1b EXP, +0x1a level). The old level the game draws is
only in UiNumber digit images (element 0x22).

A click on the battlefield maps as view_scene.c does: canvas to the wide
render (RASTER_WIDE_WIDTH / UI_W), DS x = (x - margin) / RASTER_WIDE_SCALE,
only when engine A is the touch screen (top engine != A). The game steps
the cursor toward a tap and takes a tap on the cursor as A
(MapCursor_HandleTileInput.c:60-99, Battle_ApplyTouchConfirmCancel.c:28-34).
The view's own panels (cards, list, hint bar) take clicks first; game touch
areas it does not draw (text panels) are not excluded.

Spell effects and damage numbers stay in the widened 3D (a spell on the
first enemy in the quest's first battle).

Seen in the quest movie (tools/native/onescreen fixture `battle`, physical
frames): FREE only for a few frames while the root list closes and the Cancel
panel slides in (panel state 1 counts as tile selection, so most go to
TILE), so in practice it is not a state the player sees; after acting the
facing pick (FACING, frame 22600); the second battle's results scene mode (UI_SUB_RESULTS from
frame 64049) holds the violation prompt (0x90d1, section 2 "violation"; a framed window waiting
for A) for the rest of the movie. Earlier, before the view claimed every battle frame the movie showed
battle frames as 18529 view / 7250 pass-through and results 0 view /
16433 pass-through / 272 stock layout, 149 designed/undesigned switches,
longest undesigned run 15952 frames; after it, battle 25779 / 0 / 0 and
results 16433 view / 0 / 272 stock (the world-map quest results, scene 4,
not this view), 38 switches, longest run 2479 (story and map frames).

Banners and the party pick (FFTA2_UI_TRACE frames per read sub-state,
build/native/onescreen/bt-base and bt-v1 runs, quest movie to 64700): every
battle frame was already the view's (smoke 19812 battle frames, quest
25779; 0 pass-through, 0 stock), but the game's UI layer was kept for the
start banner (quest 330 frames), the timed battle start (596) and the clear
banner (141), 1067 frames in all (smoke 167 + 298 + 141 = 606), each a
switch of the HUD between the game's layer and the view's; now 0. The
party pick (physical 59761-60544) was WATCH, and FREE for the 76 frames
the map cursor was live, without the roster or the button panels; now
DEPLOY: 783 frames, 653 of them under the tutorial line or the Proceed
prompt.

Observed with the widened battlefield (battle_wide, on in battles with or
without a view): at physical frame 22400 of the quest movie (spell landing)
main RAM is identical to a --screens ds run but SOUND8TMR/PNT (I/O
0x04000489-0x0400048b) differ; a --screens ds run with --wide-shot
(widened, no views) has the wide run's values. Why the widened draw
reaches the sound registers is not established.
tools/native/onescreen_goldens.sh reports sound-register-only differences
instead of failing; that tolerance covers every fixture.

## Gaps

- One-screen view: world-map results (scene 4: quest popup, dispatch EXP
  cards) are not claimed; game over, quest title, unit summary and the party
  and config scene tasks keep the game's layer (not seen at run time);
  deployment: what A, R and Y do (the script's; whether the script hands R to the strip scroll as well is not established), icon
  8 (L by order, not established), the Equip Units menu (not seen), and the
  inline button icon in text windows (textwin draws it 0 wide: "Press  to
  begin the battle", frame 60200); the
  old level on a level-up card is derived from EXP, not read; the free
  cursor's A/B meaning is the script's (no hints but the cursor); battlefield
  taps can land on game touch areas the view does not draw.
- Quest movie, --screens ds vs wide: main RAM 0x021f6838-0x021fb7c0 (GX
  command words) differs from somewhere between physical frames 37900 and
  50000 on, also with the agent/onescreen binary at fed1d5b07 (before this
  view's changes); DS screens and saves stay identical. Cause not
  established; the battle fixture stops at 37910.

- Free cursor, and movement vs ability tile selection, are code reading
  only; the battle script (data) drives turn sequencing.
- Physical DS screen of UiObj/Obj windows (face windows, forecast, menu,
  panels) per battle phase; battle phases that enter SUBSTATE 8/9.
- Objective text: no code labels the message line an objective.
- HP/MP gauges (only a slotPercent gauge exists), JP/AP, level-up stat
  deltas, row icons in ability lists, forecast glyphs 0xd/0xe.
- What the script does with the X/Config return 0x4000000; which input
  opens the full unit menu (builtin 0x164).
- Second pick of the mix ability; message id inside a description text request.

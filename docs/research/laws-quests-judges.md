# Laws, quests and judges: where they are implemented

No C symbol is named after laws, quests or judges. This note traces each
to code and data. Bytecode references are reproducible with
`python3 tools/scriptvm.py pseudo battle/low/low000.sbn [FN]`.

## Laws: battle/low/low000.sbn

The "low" program is the law program. Evidence:

- It is the only file of `gBattleLowScriptPathFmt` (`battle/low/low%3.3x.sbn`)
  ever loaded: `BattleScript_StartRuntimeLoad(o, 0)` is called only by
  `BattleCalc_AcquireRuntime.c:22` (kept for the whole battle at battle
  context +0xc494) and `ScriptBuiltin_RunUnitBattleScript.c` (a temporary
  load), and `BattleScript_LoadRuntimeTask.c:11` prints that id.
- Its functions read one saved byte, 370, and switch on it; their debug
  prints (discarded by builtin 6, `ScriptBuiltin_DiscardTwoArguments`) are
  push_string format operands whose labels name the law (functions 1, 2,
  3; `scriptvm.py pseudo battle/low/low000.sbn 1`).
- Byte 370 is also the message selector of the battle sub-screen:
  `EventScript_StartSavedSubDisplaySetup.c:7` shows message
  0x36b0 + byte 370, gated by a secondary save bit (:10).
- The presentation run after a violation loads
  `battle/low/laweff/%s/Law_Ihan.{ebn,obn}`
  (gBattleVisualUnitPresentationNodeResourcePathFormatStorage /
  ...ImageResourcePathFormatStorage, BattleVisual_RunUnitPresentationSequence.c:72-74).

The current law is saved byte 370 (`SaveData_GetByteVariable(0x172)`;
byte variables live at save flag array +0x100, SaveData_GetByteVariable.c:3-5).
No program reads any other law state.

### Who writes byte 370

`UiWindow_HandleBattleStartTextSequenceMessage` stores the battle's index
there (src/main/UiWindow_HandleBattleStartTextSequenceMessage.c:27-29:
flag 0x654 + index, then byte 370 = index, when the message's mode word
is 0). Its index argument is the absolute symbol `abs_00000172`, not a
literal, which is why searches for 370 or 0x172 missed it; the index
source is in `docs/mechanics/law.md`. The byte lives at
`gMainSaveBlock` + 0x2906 (0x294 + 0x2400 + 0x100 + 0x172) = 0x0212d9a6.

The other routes that can store a save byte variable store something else:

- `SaveData_SetByteVariable` (src/main/SaveData_SetByteVariable.c:3-5) is
  the only writer of the byte-variable array (`SaveData_GetFlagArray` is
  used only by the four flag/byte accessors). Of its 37 call sites
  (`grep -rn "SaveData_SetByteVariable(" src`, equal to the 37 relocations
  to 0x020d0c78 in relocs.txt), the battle-start handler above is the only
  one that stores 370 a value; the others store other constant indices,
  except the ones below.
- `EventScript_ResetSceneLocalVariablesAndFlags` clears bytes 0x171-0x190,
  so 370 is a scene-local byte that is reset to 0 (src/main/EventScript_ResetSceneLocalVariablesAndFlags.c:42-49).
- Data-driven indices: event opcodes WriteSavedByte and StoreMatchingUnitCount
  (no event command names 0x172: `python3 tools/eventscript.py dump`, then
  grep); quest group operations (sysdata 11, four {u16 flag, u16 variable,
  u8 op, u8 value} at +0x34, SaveData_ApplyFlagAndByteVariableOperation via
  MenuWidget_PackEntryGroupSaveOperations): none names 370; text-content
  records (sysdata 13, u16 at +2, MenuWidget_ApplyTextContentSaveUpdates):
  none; entry mapping bytes (0xe4 + quest +0x21, MenuWidget_UpdateEntryMappedFlagsAndBytes.c:43-58):
  no quest has +0x21 == 142; world map node bytes (0xe4 + node,
  WorldMap_LoadAreaMap.c:225, WorldMap_UpdateNodeStateEffect.c:101),
  unit removal (0x194 + n), equipment rows (0x201 +), auction (0xa9 + n).
- ScriptVm programs: builtin 0x33 (ScriptBuiltin_WriteSavedByte) never has
  the literal 370; computed indices occur only in btscr event programs,
  whose indices come from CallVmFunction operands (none is 370) and from
  callers that pass no 369-371 constant.

Emulator check (2026-11-28; `play.py watch 0212d9a6 1`, which logs every
ARM9 store and DMA write with the saved return addresses on the stack).
`tools/movies/smoke.jsonl` (power-on to the first save) writes the byte
nine times:
- 0 by `Entry`'s BSS clear and by `SaveData_ClearBlocks` (via
  `SaveData_ResetBlocksAndInitializeCounters`, at boot and at New Game);
- 0 by `EventScript_ResetSceneLocalVariablesAndFlags` at five scene starts
  (from `EventScript_OpStartSceneRuntime` and `EventScript_ProcessSceneAction`);
- 10 by `UiWindow_HandleBattleStartTextSequenceMessage` at frame 17467,
  before the first battle.

Played on from that save, the first pub quest's battle gets 1 from the same
handler before its briefing, whose top screen then shows the law
"Forbidden: Fire". Law function 0's case 1 flags an action when
`sub_2e60` (the ability's element, or the weapon's for ability 799) is 1,
`ELEMENT_01` (include/ability_data.h:16;
`scriptvm.py pseudo battle/low/low000.sbn 0`).

### Hooks (C -> law program)

All calls use the low runtime at battle context +0x94+0xc400 and set
battle flag 0xc930 bit 8 when the function returns nonzero
(Battle_CalculateAbilityEffectResults.c:430-431, Battle_ResolveActionResults.c:791-792,
Battle_ResolveQueuedFollowupActions.c:273-274,
Battle_TryDisplaceUnitAndApplyHeightChangeEffects.c:81-82,129-130,
BattleResult_BuildUnitPresentation.c:178-179, ScriptBuiltin_RunUnitBattleScript.c:21-24,
ScriptBuiltin_RunUnitCommandLoop.c:463):

| fn | C caller | arguments | when |
|---|---|---|---|
| 0 | Battle_CalculateAbilityEffectResults.c:428-431, Battle_TryDisplaceUnitAndApplyHeightChangeEffects.c:128 | source, target, ability, value, outcome flags & ~0x1000, reaction ability, operation index | after each hit of an ability effect (not in preview) and after a displacement |
| 1 | ScriptBuiltin_RunUnitBattleScript.c (battle builtin 0x15d) via BattleScript_CallFunctionWithUnitArguments.c | unit, battle context u16 +0xc93e | end of a unit's turn (btlprocess, `sub` around L_0c56) |
| 2 | ScriptBuiltin_RunUnitCommandLoop.c:463 via BattleScript_CallCommandLoopHook.c | none | in the command loop |
| 3 | Battle_ResolveActionResults.c:791, Battle_ResolveQueuedFollowupActions.c:273, Battle_CalculateAbilityEffectResults.c (lexit) via BattleScript_CallUnitOutcomeHook.c | unit | after results / reactions |
| 4 | Battle_TryDisplaceUnitAndApplyHeightChangeEffects.c:81 via BattleScript_CallUnitDisplacementHook.c | unit, displaced unit | on a displacement |
| 5 | BattleResult_BuildUnitPresentation.c:178 via BattleScript_CallUnitPresentationFallbackHook.c | unit, presented unit, ability | building a result presentation |

The C wrappers skip units with property 8 bit 0x20 (and bit 0x1 for most
hooks) or property 6 == 0 (BattleScript_Call*Hook.c). Bit 8 is cleared at
each turn start (`ScriptBuiltin_RecordUnitTurnStart.c:12`) and read by
battle builtin 0x138 (`ScriptBuiltin_HasRecordedNonzeroBattleScriptReturn.c:10`).
btlprocess.sbn after the turn-end check: if 0x138 is set and secondary
save bit 8 is clear, run builtin 0x159 (`ScriptBuiltin_RunUnitPresentationAndWait`,
the Law_Ihan presentation) and set secondary save bit 8 (builtin 0x43).
### What a violation changes

Builtin 0x159 starts `BattleVisual_StartUnitPresentationTask` ->
`BattleVisual_RunUnitPresentationTask` -> `BattleVisual_RunUnitPresentationSequence`
(BattleVisualPresentationAudioTasks.c, BattleVisualPresentationAudioTasks.c:22,
BattleVisualPresentationAudioTasks.c:36), which plays Law_Ihan, shows
message 0x90d1 (BattleVisual_RunUnitPresentationSequence.c:128) and ends in
`BattleVisual_RecordUnitPresentationSequenceCompletion(1)` (:126;
src/main/BattleVisual_RecordUnitPresentationSequenceCompletion.c:11-24). Once
per battle (it returns when secondary save bit 8 is already set):

| change | evidence |
|---|---|
| secondary save bit 8 = 1 | RecordUnitPresentationSequenceCompletion.c:14-15 |
| with battle flag 0xc930 bit 8 set: saved byte 0xe (item reward count) = 0 | :16, MenuWidget_ClearItemRewardCount.c:5 |
| secondary block +0x13c2 = 0 | :17, MenuWidget_SetEntryResultBonusSelector.c |
| saved byte 369 = 0 | :18 |
| saved byte 402 (0x192) += 1, at most 100 | :19-21 |

Effects of those values:
- Byte 369 is the side bonus the calc programs read: hit chance +-2..10
  (h_calc `sub_5dd0`), damage +-5..25 percent (v_calc `sub_67e0`) and the
  critical rate (v_calc `sub_92a0`) for one side; SpCalc's chance. A
  violation drops it to 0 for the rest of the battle (spcalc.md).
- Bit 8 blocks the battle-end reward: the result screen adds 1 to byte 0xe
  only when bit 8 is clear (UiWindowEntryResultFlowRuntime.c:201-214),
  and `UiWindow_SelectAndRequestItemRewards` gives min(byte 0xe, 3) items
  from sysdata 45 records (MenuWidget_GetItemRewardSelectionRecord), each
  slot's record chosen by a per-slot counter capped by the story stage
  (UiWindow_SelectAndRequestItemRewards.c:23-55).
- Bit 8 also selects the presentation style (BattleVisual_RunUnitPresentationSequence.c:95)
  and gates event scene mode 13 (EventScriptSceneModeSequence.c:200-202)
  and the law display (EventScript_StartSavedSubDisplaySetup.c:14).

So a broken law costs the law-bonus items of that battle (count reset and
no increment) and the byte-369 side bonus; byte 402 counts violations.
Calling byte 369 a privilege or byte 402 a violation counter is
interpretation of these uses.

While the AI plans, the same VM runs with `Battle_DispatchUnitAiGameDataNative`
(BattleUnitAiRuntime.c:494), which answers natives 5 and 6
itself and passes everything else to the GameData chain.

### The law table in code

Function 0 (`pseudo battle/low/low000.sbn 0`) returns 1 when the effect
just applied breaks law L = byte 370. Before the switch: with no target
(arg1 == 0) only laws 28, 33 and 42 are checked; laws other than
42, 49, 50, 58-60, 64, 70, 71 exempt sources with property 8 bit 0x1, or
bit 0x4 unless property 4 == 2; an effect with outcome flags 0 never
breaks a law. Cases (arg0 source, arg1 target, arg2 ability, arg3 value,
arg4 outcome flags, arg6 operation; "harms" = `sub_2d30(value, operation)`:
operation whose two-bit record 75 (native 0x6a3) has bit 0 set and, for operations 1
and 3 value > 0, for 17 value < 0):

| law | breaks when |
|---|---|
| 1, 2, 3, 4 | the element (ability+2, or the weapon's item+4 for ability 799; 0 when byte 369 == 35) is 1; 5; 6; any of 1/5/6 |
| 5, 6 | element is 0; element is not 0 |
| 7-11 | ability 799 with ability+0xb == 7 and weapon item+0x25 bit 0, 1, 2 (not bit 4), ... (selector 130-134) |
| 12-19 | harms a target whose property 5 is > 7; == 1 .. == 7 |
| 20, 21, 22 | harms a target without / with `Unit_HasItemClassPermissionOverride`; source and target differ in it |
| 23 | harms a target with a lower property 14 than the source |
| 24 | ability 799 (unless `sub_3b80()`) |
| 25, 26 | ability 1-38; ability 649-661 |
| 28-34 | a source with property 5 == 1 .. 7 uses any ability but 799 |
| 35, 36 | tile distance class `sub_2f70` nonzero / zero and ability+0xf != 1 |
| 37 | ability+0xd > 1 |
| 38 | targets itself with an ability other than 59 |
| 39 | ability+0xb == 5 |
| 40, 41 | outcome flags (1 and 4, value < 0) or (2 and 4, value > 0); same with 8 |
| 42 | two secondary-save values equal (natives 0x6ac, 0x6ad) for a source without bits 0x1/0x4 |
| 44 | harms from facing class 1 (`sub_3410`, target facing vs tiles) |
| 46-50 | save flag 1566; 1567; either; either and a target without bits 0x1/0x4; flag 1564 for a bit-0x1 target (clears 1564) |
| 52-57 | outcome flags 1 and 4 with value thresholds (20, 50, 100, compared above and below) |
| 58-60 | leaves a target (without bits 0x1/0x4) with HP 1-20, 1-100, 1-200 |
| 61-63 | low runtime word +0xc (native 0x12) >= 20, > 0, == 0 (source P-ability 874 exempt; 63 also needs ability != 799) |
| 64 | battle slot property 53 >= 60 for the source or target |
| 70, 71 | target on a tile with flag mask 18; target surface height above 9 |

Function 1 (end of turn, arg0 unit, arg1 the u16 at battle
context +0xc93e): clears save flags 1566/1567, exempts bits 0x1/0x4 and
units at 0 HP, then: 58-60 HP <= 20/100/200; 65/66 next to a collected
unit (`Battle_HasCollectedUnitWithinOneTile`) / not next to one (HP > 0);
67, 68, 69 arg1 != 1, != 3, == 0; 70, 71 own tile flag 18 / height > 9.
Functions 2-5 return 1 for law 27, 51, 43 and 45 respectively (51, 43,
45 only for units without bits 0x1/0x4).

Law ids 27, 43, 45, 51, 65-69 are thus checked outside function 0. Meanings
of the property numbers: 4, 5, 6, 8 and 14 read unit bytes +5, +7, +6, the
flag word and +0x1a (Unit_GetProperty.c:22-32); 29 is the current HP
(:63). That property 5 is the race and 14 the level is not proven here.

### Table 45

The matched C reads table 45 in
`MenuWidget_GetItemRewardSelectionRecord` (src/main/MenuWidget_GetItemRewardSelectionRecord.c:5):
item reward selection records. The reward is withheld after a violation
(section above). The record layout belongs to `types`.

## Quests: ClanPub (overlay 7) and the entry tables

The quest board ("pub") is overlay 7: 64 of the 67 `ClanPub_*` functions
are in src/ov007/. Their names call quests "entries": they build entry
slot evaluations, thresholds and lead/member slot values, and apply the
evaluation results (ClanPub_BuildEntryEvaluationThresholds.c,
ClanPub_CalculateLeadSlotEvaluationValue.c, ClanPub_ApplyEntryEvaluationResults.c,
...). Quest success for dispatched units is therefore C, not bytecode.

Data:

| table | accessor | record |
|---|---|---|
| sysdata 10 | SystemData_GetEntryResourceRecord (src/main/SystemData_GetEntryResourceRecord.c), 8 bytes, ids 0-0x1ff | |
| sysdata 11 | SystemData_GetMenuEntryDefinition (src/main/SystemData_GetMenuEntryDefinition.c), 100 bytes, ids 0-0x1ff | |
| sysdata 37 | SystemData_GetUnitEvaluationComparisonRow (ids 0-194), used by ClanPub | |
| system/rom/entrydata.pak | via entrydata_rom.idx (code strings) | |
| system/rom/JH_questtext_%d.pak | quest text | |

Bytecode touches quests through battle builtins that copy ClanPub slots
(`ScriptBuiltin_SyncWorkingEntrySlotsFromClanPub`,
`ScriptBuiltin_WaitForClanPubEntrySelectionAndCopySlots`,
`ScriptBuiltin_ApplyClanPubEntrySlotAssociations`, ...;
`scriptvm.py natives battleprocess`), and event opcodes on entry data
(`EventScript_OpBeginEntryDataPairLoads`, `EventScript_OpApplyEntryGroupResult`,
`EventScript_OpClearFlaggedEntryDayCountdown`, docs/formats/eventscript.md).
Quest-specific rules in event scripts are not catalogued yet.

## Judges

Nothing in the code or the ScriptVm programs is named or behaves like a
judge: no symbol, path or debug string contains "judge" or "jd" in that
sense (`JD_message_%d.pak` is the general message pak, gMsgPakPathFmt).
Law enforcement is the law program above plus the violation
presentation; there is no separate referee object. Unproven beyond that
search.

## Open questions

- Who writes saved byte 370 (law selection): the battle-start text handler (above).
- The law-to-text mapping (message 0x36b0 + law) belongs to
  docs/formats/text.md.
- Event-script quest logic, once eventscript.py lists its commands.

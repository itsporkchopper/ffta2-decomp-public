# Law checks (C side)

Summary. Each battle's index comes from byte 0 of the entry-data header, loaded from `system/rom/entrydata.pak`.
Quest q fights formation SystemData table 10 record q +0x00, and formation f's header is entry 2f of that pak; `python3 tools/laws.py list|quests|check` reads all three from the ROM (400 formations, law ids 0-71, 24 without a law).
The battle-start text step copies that index into save byte variable 0x172 and displays messages 0x36b0+index and 0xa410+index.
The C never compares an action with the index. It loads one BattleScript program, `battle/low/low000.sbn`, and calls its exported functions 0..5 from fixed points in action resolution.
A nonzero return sets bit 3 (0x8) of the battle-context flags word. Builtin 0x138 exposes that bit to bytecode, and builtin 0x159 plays `battle/low/laweff/<lang>/Law_Ihan.*`.
That routine clears the selection value (byte var 0x171 and secondary +0x13c2; see `clan-privileges.md`), once per battle.

Naming. Symbols are neutral. "Law" rests only on two resource paths in the same `battle/low/` directory:
- `gBattleLowScriptPathFmt` = `battle/low/low%3.3x.sbn` (main 0x0211e2f0)
- `battle/low/laweff/%s/Law_Ihan.ebn|.obn` (main 0x0211e338, 0x0211e35c)

low000.sbn is the law program and byte var 0x172 the law index (Q1, settled in the emulator). All addresses below are main (arm9) unless a module is named.

## Functions

| Address | Function | Role |
|---|---|---|
| 0x0209d348 | `EventScript_OpBeginSceneModeSequence` | event op 0x23; operand byte 2 = step (`.c:14,28`) |
| 0x02095870 | `EventScript_BeginSceneModeSequence` | step 5 = start text, 13 = presentation replay |
| 0x02096a58 | `EventScript_GetEntryDataHeaderValue` | selector 3 returns header byte 0 |
| 0x020cbab8 | `ResourceLoad_GetEntryDataHeader` | returns `gResourceLoadEntryDataPayloads[0]` (0x02131448) |
| 0x020cb968 | `ResourceLoad_BeginEntryDataPairLoads` | loads entrydata.pak files 2*id, 2*id+1 |
| 0x0209d780 | `EventScript_OpBeginEntryDataPairLoads` | event op 0x2e |
| ov007 0x02132fc0 | `ClanPub_BeginEntryResourceLoads` | id < 0x200, then the same loader with a table value |
| 0x020db730 | `UiWindow_HandleBattleStartTextSequenceMessage` | writes flag 0x654+idx and byte var 0x172 |
| 0x020db480 | `UiWindow_BuildBattleStartTextSequence` | messages 0x36b0+idx, 0xa410+idx |
| 0x02089df4 | `Scene_RunBattleStartTextSequenceAndWait` | replay in mode 1 (no save writes) |
| 0x02098e10 | `EventScript_StartSavedSubDisplaySetup` | sub screen shows 0x36b0 + byte var 0x172 |
| 0x020700dc | `BattleCalc_AcquireRuntime` | loads low000 into context +0xc494 |
| 0x020ebef4 / 0x020ebeac | `BattleScript_StartRuntimeLoad` / `LoadRuntimeTask` | queues the load, then creates the VM |
| 0x020ebdbc | `BattleScript_LoadLowScriptBlocking` | formats the `low%3.3x` path |
| 0x020ebd60 | `BattleScript_DispatchRuntimeGameDataOperations` | native handler of the low000 VM |
| 0x020ebfb4, 0x020ec018, 0x020ec228, 0x020ec1ac, 0x020ec09c, 0x020ec144 | `BattleScript_Call{EntryFunctionWithArguments, FunctionWithUnitArguments, CommandLoopHook, UnitOutcomeHook, UnitDisplacementHook, UnitPresentationFallbackHook}` | low000 functions 0, 1, 2, 3, 4, 5 |
| 0x02070acc | `Battle_CalculateAbilityEffectResults` | calls fn 0, fn 3 |
| 0x02077520 | `Battle_ResolveActionResults` | calls fn 3 |
| 0x0207af50 | `Battle_ResolveQueuedFollowupActions` | calls fn 3 |
| 0x02076bb8 | `Battle_TryDisplaceUnitAndApplyHeightChangeEffects` | calls fn 4, fn 0 |
| 0x020758d8 | `BattleResult_BuildUnitPresentation` | calls fn 5 |
| 0x0206776c | `ScriptBuiltin_RunUnitCommandLoop` | calls fn 2 (battle builtin 0x100) |
| 0x0206b0bc | `ScriptBuiltin_RunUnitBattleScript` | calls fn 1 (builtin 0x15d) |
| 0x0206a0dc | `ScriptBuiltin_HasRecordedNonzeroBattleScriptReturn` | builtin 0x138 |
| 0x0206a98c / 0x0206b0a0 | `ScriptBuiltin_RecordUnitTurnStart` / `ClearUnitBattleScriptExtraArgument` | builtins 0x158 / 0x15c |
| 0x0206a120 | `ScriptBuiltin_RunUnitPresentationAndWait` | builtin 0x159 |
| 0x020ec800, 0x020ec408, 0x020ec72c | `BattleVisual_StartUnitPresentationTask`, `RunUnitPresentationSequence`, `RecordUnitPresentationSequenceCompletion` | start the task, play Law_Ihan, apply the state changes |
| 0x0203bfe8 / 0x0203c00c | `ScriptBuiltin_Query/SetSecondarySaveBitEight` | common builtins 0x42 / 0x43 |
| 0x02066dc8 | `UnitList_CollectUnitsWithUnsetTilePosition` | returns 0 once bit 8 is set |

Where the numbers come from:
- Battle builtin numbers: `{id, callback}` pairs in `gBattleScriptBuiltinDispatchTable` (0x8a entries).
- Common builtin numbers: the same pairs in `gScriptBuiltinTable` (0x1c entries).
- Event ops: `{size, handler}` pairs at `gEventScriptOpcodeTable` (0x0211a33c). Op 0x77 is `EventScript_OpStartUnitPresentationAndWait` (0x0209edb4).

## State variables

Use `tools/play.py read ADDR LEN`.
- **Save blocks** are static: `gMainSaveBlock` 0x0212b0a0 and `gSecondarySaveBlock` 0x02129aa0.
- **Byte variable i** is at `SaveData_GetFlagArray()`+0x100+i, so base 0x0212d834 (`SaveData_GetFlagArray.c:5`, `SaveData_GetByteVariable.c:6`).
- **The battle context** is a pointer: `gBattleControl` (0x02129a74), returned by `Battle_GetContext` (0x020672ec).

| Name | Address | Meaning from the C |
|---|---|---|
| byte var 0x172 | 0x0212d9a6 | index (entry header byte 0), written at the start-text step |
| flag 0x654+idx | bit `(idx+4)&7` of 0x0212d7fe+`((idx+4)>>3)` | set when the index is shown (bit order: `BitArray_Set.c:7`) |
| secondary word0 bit 8 | 0x02129aa1 bit 0 | "presentation recorded"; once per battle |
| secondary word0 bits 9 / 12 / 13 | 0x02129aa1 bits 1 / 4 / 5 | step gates in `EventScript_BeginSceneModeSequence` (:91-102) |
| byte var 0x171 | 0x0212d9a5 | selection value, cleared on record |
| secondary +0x13c2 | 0x0212ae62 | selection copy, cleared on record |
| byte var 0x192 | 0x0212d9c6 | +1 per record, capped at 100 |
| byte var 0x0e | 0x0212d842 | cleared on record if context bit 3 is set |
| [gBattleControl]+0xc930 | u32 | bit 3 (0x8) = "a low000 function returned nonzero" |
| [gBattleControl]+0xc93e | u16 | tiles moved this turn |
| [gBattleControl]+0xc494 | 0x10-byte runtime {vm, index, task, +0xc} | shared low000 runtime |
| [gBattleControl]+0xc4a0 | s32 | ability cost just applied; returned by low000 op 0x12 |
| secondary +0x14cc / +0x14ce | 0x0212af6c / 0x0212af6e | last / previous command ability id (game-data ops 0x6ac / 0x6ad) |

Other bits of +0xc930 seen in C: 1, 2, 4, 0x10, 0x20, 0x40, bit 29 and bit 30. They live in `Battle_SetUnitSelectionEnabled`, `Battle_EnableCursorHeightWindow`, `Battle_SetMovementTileInteractionResult`, `Battle_SelectUnitCommand`, `Battle_SetCurrentUnit` and `ScriptBuiltin_RunUnitCommandLoop`. Only bit 3 is tied to low000.

## How the index is chosen

```
EventScript_OpBeginEntryDataPairLoads (op 0x2e):          // .c:7-11
  v = operand u16; v==0 -> 1; v==0xffff -> EventScript_GetSavedEntryDataSelection(); still 0xffff -> skip
  ResourceLoad_BeginEntryDataPairLoads(v, 7)            // payload[i] = entrydata.pak file 2*v+i
EventScript_BeginSceneModeSequence(5) via op 0x23:      // .c:90-97
  if bit9 && !bit12: return; bit12 = 1
  idx = header[0]                                       // EventScript_GetEntryDataHeaderValue.c:20
  UiWindow_CreateBattleStartTextSequenceIfAbsent({idx, 0}), mode c = 0
HandleBattleStartTextSequenceMessage(msg 1):            // .c:26-31; id 1 from gUiObjectInitMessageTemplate
  fb8 = idx; if mode == 0: SaveData_SetFlag(idx + 0x654, 1); SetByteVariable(0x172, idx)
BuildBattleStartTextSequence: message ids 0x36b0+idx and 0xa410+idx   // .c:46,63,89
```

The C path draws no random number and does not read the calendar. Bytecode can still overwrite 0x172 through event op 0x21 (`EventScript_OpWriteSavedByte`) or common builtin 0x33 (Q3).

## When each low000 function is called, and with what

Each wrapper calls `ScriptVm_PushArguments`, then `ScriptVm_CallFunction(vm, fn, 1)`. That looks `fn` up in the program's function tree and returns 0 when the id is absent (`ScriptVm_CallFunction.c:13-37`).
`P(u,k)` = `Unit_GetProperty(u,k)`. Every call site does `ctx+0xc930 |= 8` when the result is nonzero.

| fn | Pushed args | Returns 0 without calling if | Called when (C) |
|---|---|---|---|
| 0 | source, target, abilityId, effect value, outcome&~0x1000, reactionAbilityId, operation fn | ctx bit 30 set, preview, input bit `f1`=0 or hook suppressed (`Battle_CalculateAbilityEffectResults.c:430-434`) | once per ability effect. `f1`=1 only from `Battle_ResolveActionResults.c:332,464,607` (no position override, p9 == 0); `f1`=0 from self/queued/preview callers. Also after a displacement unless disabled (`Battle_TryDisplaceUnitAndApplyHeightChangeEffects.c:127-132`, args source, displaced, ability, 0, 0x1000, 0, -1) |
| 1 | unit, ctx+0xc93e | P(u,6)==0, P(u,8)&0x20 | builtin 0x15d (bytecode decides when) |
| 2 | none | P(u,8)&1, &0x20 | `ScriptBuiltin_RunUnitCommandLoop.c:462-464`, when command id r5 is 1..0xb |
| 3 | unit | P(u,8)&1, &0x20 | (a) reaction switch in `Battle_CalculateAbilityEffectResults.c:297-328`: ids 0x339/0x33a/0x33c, or 0x33b/0x33e/0x345 without input `f8`, when hit chance != 100 (sets it to 0); ids 0x342/0x347 under value-sign tests; cleared again if the hit fails (:351). (b) `Battle_ResolveActionResults.c:686-783`, reaction ids 0x339, 0x33a/0x33b/0x345/0x347, 0x33e. (c) a handled queued follow-up (`Battle_ResolveQueuedFollowupActions.c:98-277`) |
| 4 | source, displaced | P(u,6)==0, P(u,8)&0x20, &1 | a displacement to a valid tile (`Battle_TryDisplaceUnitAndApplyHeightChangeEffects.c:72-83`) |
| 5 | source, presentation unit, abilityId | P(u,8)&1 | no effect record passed the inclusion test (`BattleResult_BuildUnitPresentation.c:46-78,178-182`). Hook flag is 1 from `Battle_ResolveActionResults`, `Battle_ResolveSelfAbilityEffects` and `Battle_ResolveQueuedUnitSelfEffects`, 0 from `Battle_ProcessQueuedUnitTileInteractions` |

Other C inputs:
- **Context bit 30**, which suppresses fn 0: set when the command loop is forced to ability 0x276 (`ScriptBuiltin_RunUnitCommandLoop.c:137-142`); cleared at :520.
- **ctx+0xc93e**: path length - 1, or |dx|+|dy| when the tile search is absent or in mode 3 (`Battle_RunUnitMovementSelection.c:156-160`). Zeroed by builtins 0x158/0x15c. Builtin 0x158 also clears bit 3 (`ScriptBuiltin_RecordUnitTurnStart.c:12-13`).
- **+0x14cc / +0x14ce**: +0x14ce = old +0x14cc. +0x14cc = 0x139 (selection kind 5/9), 0x95 (kind 2) or the ability id (`ScriptBuiltin_RunUnitCommandLoop.c:399-409`).
- **+0xc4a0**: set to 10, or to the computed cost, by `Battle_ApplyAbilityResourceCost` (0x020770c4, `.c:24,37`). `StartRuntimeLoad` zero-fills the 0x10-byte runtime on every acquire (`.c:10`).
- **Script index**: both C loaders pass 0 (`BattleCalc_AcquireRuntime.c:22`, `ScriptBuiltin_RunUnitBattleScript.c:15`). Builtin 0x15d builds a private runtime whose +0xc stays 0.
- **What the VM can call**: low000 natives go to op 0x12 (`BattleScript_DispatchRuntimeGameDataOperations.c:11-13`). Everything else goes to `ScriptBuiltin_DispatchGameDataOperations` (unit/item/ability fields 0x600-0xb09), then `ScriptBuiltin_DispatchUnitDataQueries`, then `BattleMapObject_DispatchScriptBuiltin`, then `ScriptVm_DispatchBuiltin` (save flag/byte reads 0x30/0x32).

The comparison against the index is bytecode. Hand-off: the scriptvm disassembler on low000.sbn.

## What happens after a nonzero return

Builtin 0x138 copies bit 3 into the script result (`ScriptBuiltin_HasRecordedNonzeroBattleScriptReturn.c:10`). Whether and when bytecode then calls 0x159 is not in C.

```
ScriptBuiltin_RunUnitPresentationAndWait:               // .c:13-20
  save cursor mode; MapCursor_SetMode(0); StartUnitPresentationTask(0, 0); wait idle; restore mode
RunUnitPresentationSequence(f8 = a | b<<1):             // BattleVisual_RunUnitPresentationSequence.c
  if !(f8&1): load and draw battle/low/laweff/<lang>/Law_Ihan.ebn/.obn     // :68-89
  play effect handle and sound
  if secondary bit8 == 0: MenuGraphics_StartUnitPreviewPresentation, wait  // :95-100
  teardown
  RecordUnitPresentationSequenceCompletion(1)           // :126
  Obj_RunMessagePromptUntilClosed(0x90d1, -1, 1)        // :128
RecordUnitPresentationSequenceCompletion(a):            // .c:14-22
  if secondary bit8: return                             // once per battle
  secondary bit8 = a
  if ctx+0xc930 & 8: byte var 0x0e = 0                  // MenuWidget_ClearItemRewardCount.c:5
  secondary+0x13c2 = 0                                  // MenuWidget_SetEntryResultBonusSelector.c:6
  byte var 0x171 = 0
  byte var 0x192 = min(byte var 0x192 + 1, 100)
  BattleMapObject_RefreshAuxPlayback(ctx + 0xc728)
```

Once bit 8 is set, `UnitList_CollectUnitsWithUnsetTilePosition` returns 0 (`.c:16-17`). Otherwise it returns category-2 units whose slot tile (props 0x2e/0x2f) is 0xff/0xff.
Abilities with effect type 0x2A then get no such candidates (`Battle_ResolveActionResults.c:862-867`, `Battle_TestAbilityTargetArea.c:137,145`).

Other entries to the same sequence:
- **Event op 0x77** passes a=1, which skips the Law_Ihan files.
- **Scene step 13** clears bit 8, then starts the task with a=1 (`EventScriptSceneModeSequence.c:102-104`). With bit 9 set it runs only if bit 8 was already set (`EventScriptSceneModeSequence.c:200-204`), so the record re-runs and adds 1 to 0x192 again.

Bit 8 has two other C writers:
- common builtin 0x43 (`ScriptBuiltin_SetSecondarySaveBitEight.c:13`; it writes to address 0 when VM byte +0x2d8 is nonzero);
- `SaveData_ClearBlocks` (`.c:10`).

## Open questions

1. **Settled: low000.sbn is the law program and 0x172 the law index** (emulator, 2026-11-28; `play.py watch`/`write`, states in `docs/sessions/claude-2.md`).
   - The first pub quest's battle holds 1 at 0x0212d9a6, written by the start-text handler; its briefing shows the law "Forbidden: Fire", and low000 function 0 case 1 flags element 1 = fire.
   - With the byte overwritten to 24 (function 0: ability 799 breaks it) after the battle began, the guest's AI Attack set 0x8 in [gBattleControl]+0xc930, written by `Battle_CalculateAbilityEffectResults`; the game then showed the violation presentation and its "lost the protection of your judge" message.
   - After that presentation `BattleVisual_RecordUnitPresentationSequenceCompletion` (from `BattleVisual_RunUnitPresentationSequence`) set 0x02129aa1 bit 0 (0x38 to 0x39) and cleared byte var 0x171, the clan-privilege selection (1 to 0).
2. **What low000 functions 0-5 compare, and with which ops they read the index.** Also which btlprocess.sbn code calls builtins 0x15d, 0x138 and 0x159, and in what order. The scriptvm disassembler settles both.
3. **Whether bytecode rewrites byte var 0x172 or picks the entry id** (op 0x2e operand, or `EventScript_GetSavedEntryDataSelection`). No literal-id C writer other than the start-text handler exists. In the emulator (smoke movie plus the first pub quest) only that handler wrote a nonzero value.
   - Data-driven byte-var readers take the id from tables, so grep cannot rule them out: `MenuWidgetEntryFilteringRuntime.c:408`, `MenuWidget_Evaluate{MessageImage,TextContent}Conditions`, and event operands >= 0xc4.
   - The C contains no "daily" or random choice of the index.
4. **Settled: messages 0x36b0+i and 0xa410+i.** 0x36b0+i (group 14) is law i's label and 0xa410+i (group 42, `UiWindow_BuildBattleStartTextSequence.c:62`) its description sentence, 72 of each; 0 is no law, 1-3 are the fire, ice and lightning laws whose low000 cases test elements 1, 5 and 6 (the descriptions name weapons and abilities, as the ability-799 weapon branch does), 4 all three (`laws.py list --desc`). Still open: Flags 0x654..0x69b are read back only by `MenuWidget_CollectFlaggedMessageIndices` (0x02106a60). It lists every i < 0x48 whose flag is set (`MenuWidget_CollectFlaggedMessageIndices.c:20`). Which menu uses that list is unknown.
5. **What byte var 0x192 gates.** It has no literal-id C reader (see the caveat in Q3). Emulator (quest movie, a write watch and a read watch on 0x0212d9c6): it goes 0 to 1 at the forced violation, written by `BattleVisual_RecordUnitPresentationSequenceCompletion` after reading it; the only other access up to frame 60136 is the save copy, so no reader ran in that span. No script reads it by a literal id either. In the event VM, byte variables are read through value query 0 (`gEventScriptValueQueries[0]` is `EventScript_QuerySavedByte`, config/usa/arm9/relocs.txt:32427), and across all 988 `eventscript.py dump` listings no query-0 operand lies in 0x190-0x194. (The one 0x192 operand is query 0x19, `EventScript_QueryItemIdIfOwned`, an item id.) Event operands that indirect through byte variables are u8 values >= 0xc4 (`EventScript_CreateUnitEntranceTask.c:16`), so they cannot name 0x192. In the ScriptVm, `ScriptBuiltin_ReadSavedByte` (native 0x32, `ScriptVmBuiltinTable.c:51`) is called 219 times across the 116 `scriptvm.py dump` programs. 116 calls push a literal id, covering 401, 403 and 404 but never 402; the other 103 pass a computed id (a local), which this search cannot resolve.
6. **Meanings of the gates** are unknown: P(u,6), P(u,8) bits 0x1/0x20, ctx bit 30 (ability 0x276), effect type 0x2A, and the reaction ids above. Seen in the first pub quest's battle (unit flag word +0x0a per actor, list at [gBattleControl]+0x9db8+0x25a0): bit 0x1 is set on the three enemy units (template 0) and on no party unit; bit 0x4 only on the unit the battle screen labels a guest, whose template (property 4) is 2. low000's exemption (bit 0x1, or bit 0x4 unless property 4 == 2) therefore spares those enemies but not that guest, whose Attack broke the forced law 24 in the Q1 test.

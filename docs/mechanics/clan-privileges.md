# Pre-battle selection value (candidate: clan privileges)

Before a battle, a scene-mode step opens a one-choice list of indices 1..0x40, each unlocked
by a save flag from system-data table 35. The chosen index is written to save byte variable
0x171, to a reward-bonus selector byte and to a metadata byte. Battle C reads 0x171 to change
readiness gain, a derived battle-slot byte, ability cost, reactions and a map-object check;
reward C reads the selector to raise post-quest gains. The end of the `Law_Ihan` presentation
clears both. Calling this the game's "clan privilege" is a candidate identification only (see
Open questions); this file uses neutral names.

All addresses are in `main` (arm9) unless a module is named. Pseudocode cites `src/main/<file>.c:line`.

## Functions

| Function | Address | Role |
|---|---|---|
| EventScript_BeginSceneModeSequence | 0x02095870 | step 6 opens the selection window |
| UiWindow_CreateMessageIndexSelectionWindowIfAbsent | 0x020dfab8 | creates the window object |
| UiWindow_HandleMessageIndexSelectionMessage | 0x020dbac8 | list build, row gating, commit |
| MenuWidget_CollectFlagEnabledMessageIndices | 0x0210699c | lists the unlocked indices 0..0x40 |
| MenuWidget_IsMessageIndexFlagEnabled | 0x02106954 | unlock test for one index |
| MenuWidget_HasMessageIndexSelectionRestriction | 0x02106a38 | restriction test for one index |
| MenuWidget_PassesMessageIndexSelectionGroupGate | 0x020f63dc | decides whether restrictions apply |
| MenuWidget_HasFlagEnabledMessageIndex | 0x02106a18 | "any index unlocked" (menu availability) |
| SystemData_GetMessageIndexRecord | 0x020cb850 | table 35 record, index clamped 0..64 |
| MenuWidget_Set/GetEntryResultBonusSelector | 0x020f5e20 / 0x020f5e38 | selector byte |
| UiWindow_ApplyEntryResultBonus | 0x020fc084 | selector 0x33..0x35, 0x39..0x3e |
| UiWindow_ApplyAndDisplayEntryResults | 0x020ff458 | applies reward values (calls the above) |
| UiWindow_CalculateEntryUnitGrowthBonus | 0x020fc23c | selector 0x36..0x38 |
| UiWindow_ProcessEntryResultFlowState | 0x02100300 | clears selector (state 6) |
| BattleVisual_RecordUnitPresentationSequenceCompletion | 0x020ec72c | clears selector and 0x171 |
| Battle_GetUnitOrderReadinessIncrement | 0x02060f18 | 0x171 = 0x0b..0x0f |
| BattleSlot_UpdateDerivedProperties | 0x020b9e78 | 0x171 = 0x15, 0x16 |
| Unit_CalculateAbilityCost | 0x020b8664 | 0x171 = 0x22 |
| Battle_ApplyAbilityResourceCost | 0x020770c4 | 0x171 = 0x22 |
| BattleMapObject_IsTileAuxPlaybackAllowed | 0x020fad24 | 0x171 = 0x2f |
| Battle_CheckReactionAbilityWithFlagSet | 0x020636dc | 0x171 = 0x40 |
| EventScript_ResetSceneLocalVariablesAndFlags | 0x020977d0 | zeroes byte vars 0x171..0x190 |
| ScriptBuiltin_ReadSavedByte / WriteSavedByte | 0x0203bd8c / 0x0203bdc8 | script access to any byte var (no C callers) |

## State variables

| Name | Symbol + offset | Address | Notes |
|---|---|---|---|
| byte var 0x171 (battle selection) | gMainSaveBlock+0x2694+0x100+0x171 | 0x0212d9a5 | SaveData_GetByteVariable.c:5-6 (flag array = main+0x2694, SaveData_GetFlagArray.c:5) |
| byte var 0x192 (counter, max 100) | same base +0x192 | 0x0212d9c6 | bumped on law presentation |
| reward-bonus selector | gSecondarySaveBlock+0x13c2 | 0x0212ae62 | MenuWidget_SetEntryResultBonusSelector.c:3-6 |
| selected message index | gMainSaveBlock+0x44 | 0x0212b0e4 | SaveData_SetSelectedMessageIndex.c:5 |
| presentation-recorded bit | gSecondarySaveBlock word 0 bit 8 | 0x02129aa0 | RecordUnitPresentationSequenceCompletion.c:14-15; SaveSecondaryControlFlags.unitPresentationRecorded (include/save_data.h) |
| window-gate bits | gSecondarySaveBlock word 0 bits 9, 13 | 0x02129aa0 | EventScriptSceneModeSequence.c:170-173; SaveSecondaryControlFlags.preserveSavedState, bit13 (include/save_data.h) |
| group gate list | gSecondarySaveBlock+0x13a0 (u16[8]), +0x13c1 bit 0 | 0x0212ae40 | PassesMessageIndexSelectionGroupGate.c:2-3 |
| table 35 pointer | gSystemDataTables[35].v | 0x02131570 | SystemDataTableLoads.c:82; 65 records x 4 bytes {u16 restrictFlag, u16 unlockFlag} |
| restricted indices | gUiWindowMessageIndexSelectionRestrictedIndicesStorage | 0x0211b114 | ROM bytes 36 37 38 |
| restricted scene id | gUiWindowMessageIndexSelectionRestrictedSceneResourceEntryIdsStorage | 0x0211b030 | ROM u16 0x0018 |

Neighbouring roster counters (roster base = gMainSaveBlock+0x80 = 0x0212b120), checked and
**not** written by the selection path above: s32 +0x25dc (0x0212d6fc, 0..99999999,
SaveData_AdjustBoundedIntCounter.c:6-15), s16 +0x25e0 (0x0212d700, 0..9999,
SaveData_AdjustChargeAmountClamped.c:6-16), four bytes +0x25e4..7 (0x0212d704..07, 1..99,
SaveData_AdjustBoundedByteCounter.c:5-13), byte +0x25e8 (0x0212d708, <0x80,
SaveData_SetCounterAdjustmentRecordId.c:5-9). The four bytes are read as thresholds by
ClanPub_AreCappedThresholdsMet (ov007, 0x02133120; ClanPub_AreCappedThresholdsMet.c:8-20) and
changed by quest results (UiWindowEntryResults.c:155) and by
UiWindow_ApplySavedCounterAdjustment (0x020dc4f0; mode 0 set-to, 1 add, 2 subtract,
UiWindow_ApplySavedCounterAdjustment.c:38-48). ov012 `CharaMake_ApplyChoiceResult` also adjusts the four bytes
(`SaveData_AdjustByteCounterZero..Three`; see recruitment.md "Not recruitment"). No C path links them to byte var 0x171.
Steps 5/6/13 of `EventScript_BeginSceneModeSequence` run from event opcode 0x23
(`EventScript_OpBeginSceneModeSequence`, 0x0209d348; operand byte 2 = step, `.c:14,28`).

## Choosing (pre-battle)

```
EventScript_BeginSceneModeSequence step 6:                      // :98-104
  if secondary.bit9 and not secondary.bit13: return 0            // no window
  secondary.bit13 = 1; UiWindow_CreateMessageIndexSelectionWindowIfAbsent()
  // step 5 just before it builds the battle-start text sequence (:95-97)

window open (msg 1):                                             // HandleMessageIndexSelectionMessage.c:66-80
  applyRestrictions = !GroupGate() or SaveData_GetFlag(0x7cd)
window show (msg 7): list = CollectFlagEnabledMessageIndices(storage, 0x41)  // :86
  for i in 0..0x40: if IsMessageIndexFlagEnabled(i): append i     // CollectFlagEnabledMessageIndices.c:14-23
  IsMessageIndexFlagEnabled(i):                                   // IsMessageIndexFlagEnabled.c:9-17
    i == 0 -> false; f = table35[i].unlockFlag; f == 0 -> false; else SaveData_GetFlag(f)
  (OrDefault: when none, storage[0] = 1 -- CollectFlagEnabledMessageIndicesOrDefault.c:7)
row draw (msg 0xe), row disabled when:                           // :194-219
  applyRestrictions and i < 0x41 and table35[i].restrictFlag != 0   // MenuWidget_HasMessageIndexSelectionRestriction.c:5-7
  or i in {0x36,0x37,0x38} and EventScript_GetSceneResourceEntryId() == 0x18
GroupGate():                                                     // PassesMessageIndexSelectionGroupGate.c:12-26
  if secondary[0x13c1] & 1: return false; if list[0]==0: return true
  n = count of list ids (up to 8, stop at 0) whose saved entry record is NOT in states 5,6,8,10-12,14
  return n < 2
commit (msg 0x10, confirmed, selected != 0, answer 0):           // :224-234
  byteVar[0x171] = sel; metadata[0x44] = sel; selector = sel
  (choosing "none" -- msg 0x10 with f8&1 -- sets sel = 0; :240-242)
```
Row names and descriptions are message ids 0x3a98+i and 0xa7f8+i (:197, :222).

## Effects read by battle C

`P(unit)` below is the shared predicate written out in every reader (e.g.
Battle_GetUnitOrderReadinessIncrement.c:34-46): `(unitFlags & 1)==0 and (unitFlags & 4)==0
and (unitFlags & 0x20)==0`, or `Unit_GetProperty(unit,4)==2` (byte unit+0x5). unitFlags is the
u16 at unit+0x0a (include/unit.h:44, Unit_GetProperty.c:29).

```
Battle_GetUnitOrderReadinessIncrement (r4 = base, doubled/halved first; :25-31):
  if r4 != 0 and P(unit): 0x0b:+2  0x0c:+4  0x0d:+6  0x0e:+8  0x0f:+10       // :47-54
BattleSlot_UpdateDerivedProperties: r7 = derived(0x5d) [+1 if flag 0x37]
  if P(unit): 0x15: r7+1   0x16: r7+2;  slot+0x0f = r7 (BattleSlot property 0x34)  // :64-73
Unit_CalculateAbilityCost: cost = record.baseCost (x2 for passive 0x357/0x36a, /2 for 0x35e)
  if (unitFlags & 8) and P(unit) and 0x171==0x22: cost >>= 1; then cost = max(cost,1)  // :34-61
Battle_ApplyAbilityResourceCost, when context(+0xc4b0) & 4:                    // :17-24
  unit+0x38 -= (0x171==0x22 ? 5 : 10), floor 0; context+0xc4a0 = 10
Battle_CheckReactionAbilityWithFlagSet: reaction = Unit_GetProperty(b,0x28)
  if reaction == 0: if P(b) and 0x171==0x40: reaction = 0x33d else return 0  // :51-67
BattleMapObject_IsTileAuxPlaybackAllowed: when record bit 17 is 0,
  allowed only if 0x171 == 0x2f                                                // :11-16
```
`unit+0x38` is `Unit.currentSecondaryResource` (include/unit.h:65; Unit_GetProperty.c:49, case 31).

## Effects read by reward C (selector byte)

```
UiWindow_ApplyEntryResultBonus(a, kind):                       // ApplyEntryResultBonus.c:9-42
  kind 0: 0x39/0x3a/0x3b -> a + max(1, (u32)(a*0.1/0.2/0.3))   // used on the s32 +0x25dc gain
  kind 1: 0x33/0x34/0x35 -> a + 2/4/6                           // equipment-learning progress gain
  kind 2: 0x3c/0x3d/0x3e -> a + max(1, (u32)(a*0.1/0.2/0.3))   // used on the s16 +0x25e0 gain
  other selector -> a
  (skipped when window.fd8_2 set; UiWindowEntryResults.c:87,117,122)
UiWindow_CalculateEntryUnitGrowthBonus(a, slot):               // CalculateEntryUnitGrowthBonus.c:12-37
  base = slot prop 0x3b; a==0 -> base
  n = slot prop 0x35 ? max(1, (a*20/100)*prop35/100) : 0
  k = {0x36:1, 0x37:2, 0x38:3}[selector]; x = k ? max(1, a*k/10) : 0
  return min(base + n + x, 999)
```

## Losing it (law presentation end)

```
BattleVisual_RecordUnitPresentationSequenceCompletion(a)  // called with 1 at the end of
  // BattleVisual_RunUnitPresentationSequence (battle/low/laweff/%s/Law_Ihan.ebn)
  if secondary.bit8: return                                   // :14 (once per battle)
  secondary.bit8 = a
  if battleContext(+0xc930) & 8: byteVar[0x0e] = 0            // :16, MenuWidget_ClearItemRewardCount
  selector = 0; byteVar[0x171] = 0                            // :17-18
  byteVar[0x192] = min(byteVar[0x192] + 1, 100)               // :19-21
  BattleMapObject_RefreshAuxPlayback(context + 0xc728)        // :22
```
Other resets: selector = 0 in UiWindow_ProcessEntryResultFlowState state 6 (:98-99);
byte vars 0x171..0x190 = 0 in EventScript_ResetSceneLocalVariablesAndFlags (:42-49).
Bit 8 also stops later law presentations from starting the unit-preview strip
(BattleVisual_RunUnitPresentationSequence.c, `useUnitPreviewPresentation`).

## Script VM hand-off

Byte var 0x171 is also reachable from bytecode through ScriptBuiltin_ReadSavedByte /
ScriptBuiltin_WriteSavedByte (builtin table entries, no C callers). Whether sp_calc.sbn,
e_calc/h_calc/t_calc/v_calc.sbn, btlprocess.sbn or the event scripts read 0x171 is unknown
until tools/scriptvm/ can disassemble them; values 1..0x40 with no C reader above
(0x01-0x0a, 0x10-0x14, 0x17-0x21, 0x23-0x2e, 0x30-0x32, 0x3f) have no literal-id C reader. Data-driven readers take
the byte-var id from a table and cannot be ruled out by grep: `MenuWidgetEntryFilteringRuntime.c:408`,
`MenuWidget_Evaluate{MessageImage,TextContent}Conditions`, `EventScript_*` operands >= 0xc4 and `SaveData_AdvanceCalendarDays.c:18-20`.

## Open questions

1. Is this the game's clan-privilege mechanic? C evidence for: one pre-battle pick, unlock
   flags per entry, battle/reward effects, cleared by the `Law_Ihan` presentation. Settling
   test: in a battle with a privilege chosen, `play.py read 0x0212d9a5 1` and `read 0x0212ae62 1`
   should hold the choice; break the law and both should read 0.
2. What do 0x171 values without C readers do? Needs the script disassembler (see above).
3. What unlocks each index (which code sets table-35 unlock flags), and what the four roster
   bytes +0x25e4..7 represent: unknown; table 35 contents need `play.py read` at the pointer
   stored at 0x02131570 once system data is loaded.
4. Meaning of P(unit) (flag bits 1/4/0x20, property 4 == 2), of derived property 0x5d and of
   BattleSlot property 0x34: unknown from these functions.
5. What sets battle context +0xc930 bit 8 for the item-reward clear: ScriptBuiltin_RunUnitBattleScript
   sets it when a low000.sbn function returns nonzero (law track; see law.md).
6. What sets window.fd8_2 (bonus skip) in the result window: not traced.

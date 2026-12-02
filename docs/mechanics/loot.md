# Loot (battle item drops and pickups)

The C never picks a loot item: every battle drop calls SpCalc `battle/calc/v_calc.sbn` (program 4) function 0x4007
with the defeated unit, and a nonzero result is the item ID. The C only decides whether to ask (unit flag tests, a
duplicate filter, an override bit) and then does `Inventory_AdjustQuantity(id, +1)`, a bounce animation and a notice.
Drop tables, chances and any law/clan effects are not in the C paths traced; v_calc's only RNG native is 4 ->
`Battle_NextRandomU16` 0x0206f264 (`BattleCalc_DispatchNative.c:21-22`).

## Functions

| Function | Address | Role |
|---|---|---|
| BattleCalc_CallFunction | 0x02070478 | Binds SpCalc program `n` (`q->e[n].b`) into the VM at `q+0x38`, pushes varargs by format, runs function `x` (`src/main/BattleCalc_CallFunction.c:7-13`). Result = ScriptVm_CallFunction's r0. |
| BattleCalc_LoadResourcesTask | 0x02070074 | Loads the 5 programs from `gBattleCalcProgramPaths` 0x0211c71c (`BattleCalc_LoadResourcesTask.c:15`); index 4 is `battle/calc/v_calc.sbn`. |
| Battle_ResolveActionResults | 0x02077520 | Queues a state-change record per target that newly has unit flag 1 or 2 or fades out (`Battle_ResolveActionResults.c:643-646`); ORs in the drop override (`:492`). |
| BattleResult_HasDropQueryOverride | 0x020774ec | True if any effect result (0x2c-byte records) has flags bit 0x2000000 (`BattleResult_HasDropQueryOverride.c:11`). |
| Battle_AppendUnitStateChangeRecord | 0x020766e8 | Builds the record: type +0x14 = 2 fade-out / 1 flag-2 / 0 otherwise, b0 = same-unit self effect, b1 = equipment recovery, b3 = drop override (`Battle_AppendUnitStateChangeRecord.c:17-27`). |
| Battle_ResolveQueuedStateChangeResultsAndDrops | 0x0207aac0 | Action-path drop resolution; called from Battle_ResolveActionSequence 0x0207bbfc. |
| BattleVisual_RunUnitHideAndDropEffects | 0x020817a0 | Presents the action-path drops (bounce at the unit's tile when `dropItemId != 0`). |
| BattleVisual_RunUnitStateChangeSequence | 0x0206cf80 | Script-command path (from ScriptBuiltin_RunUnitActionCommand 0x0206a9d4). |
| ScriptBuiltin_ProcessUnitHideAndRemovalSequence | 0x0206c0f8 | BattleScript builtin path; reads the unit with `ScriptVm_ReadArguments`. |
| BattleMapObject_RunUnitHideAndItemDrops | 0x020fb1b0 | Map-object/tile-interaction path (from BattleMapObject_ProcessUnitTileInteractions 0x020fb4c4). |
| BattleVisual_RequestItemIncrementAndShowDrop | 0x0206cea0 | Adds the item, spawns the bounce, queues the notification (`:16-37`). |
| BattleMapObject_SelectItemByCalculation | 0x020fbd7c | Tile-item pickup: SpCalc program 4, function 0x4001, args (unit, tile data, 1) (`:7`). |
| BattleMapObject_SelectItemAndRequestInventoryIncrement | 0x020fbdc8 | Adds the picked item unless the actor's unitFlags bit 0x1 is set (`:9-12`). |
| BattleCalc_DispatchNative | 0x02070224 | SpCalc natives: 4 = `Battle_NextRandomU16` (LCG at battle context+0xc944, `Rand_NextU32` outside battle, `Battle_NextRandomU16.c:5-9`); 0x11/0x12 = calc state slots and flags (`BattleCalc_DispatchNative.c:24-92`); all others -> `ScriptBuiltin_DispatchGameDataOperations` 0x020cceb0 (`BattleCalc_DispatchNative.c:94`). |
| Inventory_AdjustQuantity | 0x020f1358 | The single inventory write used by every path. |
| DropItemRenderer_* | 0x02102f6c-0x0210364c | Drop sprite load, bounce and draw only; no game logic. |

## State

| What | Where | Notes |
|---|---|---|
| SpCalc runtime | battle context + 0xc46c (`Battle_GetContext() + 0x6c + 0xc400`) | `e[5]` {?, program ptr} pairs, VM ptr at +0x38 (`BattleCalc_CallFunction.c:4`). |
| Unit flag bits | unit property 0x27 (bit array), `Unit_TestFlagSafe` 0x020b5980 | Indices 1, 2 and 5 are used here; their names are unknown. |
| unitFlags | unit +0xa (u16), `Unit_GetProperty(u, 8)` 0x020b4e18 (`include/unit.h:44`, `Unit_GetProperty.c:29`) | Bits 0x1 and 0x400 gate drops. |
| Inventory | `gMainSaveBlock` 0x0212b0a0 + 0x1c3c = 0x0212ccdc (`Inventory_GetEntryArray.c`) | 4-byte entries {u16 id, s8 equipped, s8 owned}. IDs 1..0x19b: 0x19c entries at +0; 0x19c..0x1ae: 0x13 entries at +0x670; 0x1af..0x27a: 0xcc entries at +0x6bc (`Inventory_GetEntryArrayForItem.c:7-11`, ROM asm confirms r0 = base for the first range). |
| Drop query format strings | 0x0211c6a4, 0x0211c6c8, 0x0211c8f4, 0x0211e60c | All `"%d"`: one int argument, the unit. |

## Decision logic

Action path, `Battle_ResolveQueuedStateChangeResultsAndDrops`
(`src/main/Battle_ResolveQueuedStateChangeResultsAndDrops.c`):

```
for n in records: if n.type == 2: every other record m with m.unit == n.unit -> m.type = 3   // :67-79
for n in records (removed from list as visited):                                            // :82-84
    if n.type == 3: skip                                                                    // :85
    if n.type == 0 and not unitFlag(n.unit, 1): skip                                        // :86
    e = new unit result; e.flags = n.type | (0x80 if n.b0 or n.b2); e.drop = 0             // :87-90
    if n.b0: e.b1b |= 0x80; clear unit flag 5; move n to list l10; skip                     // :91-96
    if (n.type == 0 and !(unitFlags & 0x400) and (unitFlags & 1) and !n.b2) or n.b3:         // :97-98
        e.drop = SpCalc(v_calc, 0x4007, n.unit)                                             // :100
        if e.drop: Inventory_AdjustQuantity(e.drop, +1); append notification {+0x10 = id,
                   +0x1c = 0} to result list b+0x18                                          // :101-108
```

So the override bit b3 (an effect result with flag 0x2000000) forces the
query for units that fail the type/unitFlags test, but not for b0 records or
units filtered at :85-86.

Script-command path, `BattleVisual_RunUnitStateChangeSequence`
(`BattleVisual_RunUnitStateChangeSequence.c:78-103`): inside `if unitFlag(u,1)
or unitFlag(u,2)`: if `p9` or `Unit_CanTriggerEquipmentRecovery(u)`, run
ability 0x3b instead (no drop); else if `!(unitFlags & 0x400) and (unitFlags &
1) and !unitFlag(u,2)`, drop = SpCalc(v_calc, 0x4007, u); nonzero drop ->
`BattleVisual_RequestItemIncrementAndShowDrop`.

Builtin path, `ScriptBuiltin_ProcessUnitHideAndRemovalSequence` (`:46-77`):
if `unitFlags & 1`, drop = SpCalc(v_calc, 0x4007, u); no unit-flag or 0x400
test; nonzero -> `BattleVisual_RequestItemIncrementAndShowDrop`.

Map-object path, `BattleMapObject_RunUnitHideAndItemDrops` (`:56-100`): skip
units with neither flag 2 nor flag 1; skip deferred hides (flag 0x400 when
`flag != 0`); after the hide sequence require `unitFlags & 1`, not flag 2,
`+0x14 == 0`, and not `Unit_CanTriggerEquipmentRecovery`; then drop =
SpCalc(v_calc, 0x4007, u); nonzero -> notification, `Inventory_AdjustQuantity(id,
+1)`, bounce at the unit's tile.

`Unit_CanTriggerEquipmentRecovery` 0x02063524: unit has equipment ID 0x189 and
its battle slot property 0x38 bit 0x8000 is clear (`:11-12`).

Tile pickups (ability with `Ability_UsesTileItemCollectionEffect` 0x02048ca8,
`Battle_ResolveActionResults.c:359-362`): item = SpCalc(v_calc, 0x4001, actor,
tile data, 1); added only when the actor's `unitFlags & 1` is clear.

Inventory write, `Inventory_AdjustQuantity(id, delta)` (`:16-50`): delta 0 or
id 0 -> no-op; id > 0x27a clamps to 0x27a; find the entry with that id in its
range, else (delta > 0) the first empty entry, else fail and return 0; owned
count clamps to 0..99 and the overflow (or underflow) is returned; a count at
or below 0 compacts the range.

## Other item grants seen in C (not battle drops)

- `EventScript_AdjustInventoryQuantity` 0x0209d890: event-script command,
  item u16 at p+2 (0xffff = last script result), signed delta at p+4 (`:6-9`).
- `UiWindow_SelectAndRequestItemRewards` 0x020fecf0 (from
  UiWindow_HandleItemRewardListMessage 0x020ff11c): count = byte variable 0xe,
  at most 3. Bucket i = first of `gUiWindowItemRewardSelectionThresholds`
  0x0211b650 {200, 400, 680, 1030} with saved event state <= it (4 if none);
  n = (i+1)*10. For reward k, counter variable `gUiWindowItemRewardCounterVariableIds`
  0x0211b658 {0xb, 0xc, 0xd}[k]: if counter >= n, index = (Rand_NextU32 >> 16)
  % n, else index = counter and the counter increments. Item = field k of
  8-byte record `index` (clamped 0..49) in SystemData table 45; +1 to inventory
  (`:27-53`). Rand_NextU32 0x0201eb88 is the 64-bit LCG in `gRngState`
  0x02126004 (`RandState.c`, `RandState.c`).
- Script natives: `EventScript_DispatchVmNative` 0x02100e34 native 0x4000 (`:18-22`) and
  `ScriptBuiltin_DispatchGameDataOperations` op 0xb05 (`:1613-1617`) call `Inventory_AdjustQuantity(item, delta)`.
- `UiWindow_ApplyAndDisplayEntryResults` 0x020ff458 adds each listed item result (`:98`);
  `MenuWidget_ProcessTimedEntryFlowState` 0x020f795c removes (state 5, `:268`) or adds (state 10, `:281`) its entries.
  Where those lists come from is not traced here.
- Auction milestone reward type 8 and auction lot wins add items (see auction.md).
- `Battle_ResolveActionResults.c:686-709`, reaction ability case 0x339: adds
  +1 of the action's item argument when the target's unitFlags bit 0x1 is clear.

## Open questions

- Drop table, chance, and any law/clan-privilege effect: inside v_calc.sbn function 0x4007 (0x4001 for tiles),
  possibly via game-data ops reached through `ScriptBuiltin_DispatchGameDataOperations`. Settle with the SpCalc
  disassembler: list the natives 0x4007 calls.
- Meanings of unit flag indices 1, 2, 5 and unitFlags bits 0x1, 0x400:
  unknown. A runtime trace of a KO'd enemy vs a KO'd party member would settle
  bit 0x1 (drops require it set; tile pickups require it clear on the actor).
- Which effects set result flag 0x2000000 (the drop override): unknown; grep
  the effect-result writers in Battle_ResolveActionResults' callees.
- Writer of record bit b2 (+0x16 bit 2): not Battle_AppendUnitStateChangeRecord;
  unknown.
- What UI triggers UiWindow_HandleItemRewardListMessage, and what byte
  variables 0xb-0xe and table 45 are: unknown from this code.

#include "battle_unit_sort_comparators.h"

#include "battle_action.h"
extern s32 Unit_GetBattleSlotProperty(u32 unit, s32 propertyId);
extern s32 abs(s32 x);

s32 UnitSort_CompareTileDistanceToReferenceUnit(void *firstRecord, void *secondRecord)
{
    u32 *firstRecordWords = (u32 *)firstRecord;
    u32 *secondRecordWords = (u32 *)secondRecord;
    u32 firstUnit = *firstRecordWords;
    u32 secondUnit = *secondRecordWords;
    UnitAiRuntime *battleCurrentUnitAiRuntime = gBattleCurrentUnitAiRuntime[0];
    s32 x = abs(Unit_GetBattleSlotProperty(firstUnit, 0x2e) - Unit_GetBattleSlotProperty(battleCurrentUnitAiRuntime->actingUnit, 0x2e));
    s32 firstTileDistance = x + abs(Unit_GetBattleSlotProperty(firstUnit, 0x2f) - Unit_GetBattleSlotProperty(battleCurrentUnitAiRuntime->actingUnit, 0x2f));
    s32 y = abs(Unit_GetBattleSlotProperty(secondUnit, 0x2e) - Unit_GetBattleSlotProperty(battleCurrentUnitAiRuntime->actingUnit, 0x2e));
    s32 secondTileDistance = y + abs(Unit_GetBattleSlotProperty(secondUnit, 0x2f) - Unit_GetBattleSlotProperty(battleCurrentUnitAiRuntime->actingUnit, 0x2f));
    if (firstTileDistance < secondTileDistance) return -1;
    if (firstTileDistance > secondTileDistance) return 1;
    return 0;
}

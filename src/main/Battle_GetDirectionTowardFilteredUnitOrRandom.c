#include "types.h"
#include "battle_action.h"
extern s32 UnitList_BuildFilteredSortedBattleUnits(UnitAiRuntime *listContext, u32 filterFlags, u32 sortMode);
extern u32 UnitList_GetFilteredBattleUnitAtIndex(UnitAiRuntime *listContext, s32 i);
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern u32 Rand_NextU32(u32 a);
extern s32 Dir_FromDelta(s32 deltaX, s32 deltaY);
s32 Battle_GetDirectionTowardFilteredUnitOrRandom(UnitAiRuntime *aiContext)
{
    s32 i;
    s32 filteredUnitCount;
    u32 filteredUnit;
    u32 actingUnitTileX, actingUnitTileY, filteredUnitTileX, filteredUnitTileY;
    filteredUnitCount = UnitList_BuildFilteredSortedBattleUnits(aiContext, 2, 0);
    if (filteredUnitCount == 0) return Rand_NextU32(0) & 3;
    i = 0;
    goto cd;
b:
    filteredUnit = UnitList_GetFilteredBattleUnitAtIndex(aiContext, i);
    if (aiContext->actingUnit == filteredUnit) goto nx;
    actingUnitTileX = Unit_GetBattleSlotProperty(aiContext->actingUnit, 0x2e) & 0xff;
    actingUnitTileY = Unit_GetBattleSlotProperty(aiContext->actingUnit, 0x2f) & 0xff;
    filteredUnitTileX = Unit_GetBattleSlotProperty(filteredUnit, 0x2e) & 0xff;
    filteredUnitTileY = Unit_GetBattleSlotProperty(filteredUnit, 0x2f) & 0xff;
    return Dir_FromDelta((s8)(filteredUnitTileX - actingUnitTileX), (s8)(filteredUnitTileY - actingUnitTileY));
nx:
    i++;
cd:
    if (i < filteredUnitCount) goto b;
    return Rand_NextU32(0) & 3;
}

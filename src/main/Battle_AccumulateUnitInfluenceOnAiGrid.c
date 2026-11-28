#include "types.h"
#pragma opt_loop_invariants off
extern u32 Unit_HaveDifferentUnitFlagsBit0(u32 firstUnit, u32 secondUnit);
extern s32 Unit_PassesObserverHiddenStateFilter(u32 observerUnit, u32 observedUnit);
extern s32 Unit_TestFlag(u32 unit, s32 flagIndex);
extern u32 Rand_NextU32(u32 a);
extern s32 Unit_GetBattleSlotProperty(u32 unit, s32 propertyId);
extern s32 abs(s32 value);
extern u8 *Battle_GetAiGridCellRecord(u32 *aiContext, u32 tileX, u32 tileY);
void Battle_AccumulateUnitInfluenceOnAiGrid(u32 *aiContext, u32 influenceSourceUnit)
{
    s32 gridTileY;
    u32 contributingUnit;
    s32 usePrimaryInfluenceChannel;
    s32 gridTileX;
    s32 accumulatedInfluence;
    s32 influenceRadius;
    s32 distanceWeight;
    s32 unitTileY;
    u32 *gridContext;
    s32 unitTileX;
    s32 tileDistance;
    u8 *gridCell;
    gridContext = aiContext;
    contributingUnit = influenceSourceUnit;
    usePrimaryInfluenceChannel = Unit_HaveDifferentUnitFlagsBit0(*gridContext, contributingUnit);
    if (usePrimaryInfluenceChannel != 0) {
        if (Unit_PassesObserverHiddenStateFilter(*gridContext, contributingUnit) == 0) return;
    }
    if (Unit_TestFlag(*gridContext, 0x1d) != 0) {
        if (Rand_NextU32(0) % 100 > 0x32) usePrimaryInfluenceChannel ^= 1;
    }
    if (Unit_TestFlag(*gridContext, 0x1e) != 0) usePrimaryInfluenceChannel ^= 1;
    unitTileX = Unit_GetBattleSlotProperty(contributingUnit, 0x2e);
    unitTileY = Unit_GetBattleSlotProperty(contributingUnit, 0x2f);
    influenceRadius = Unit_GetBattleSlotProperty(contributingUnit, 0x34);
    if (influenceRadius != 0) influenceRadius++;
    gridTileY = 0;
    goto ycond;
yb:
    gridTileX = 0;
    goto xcond;
xb:
    tileDistance = abs(gridTileX - unitTileX) + abs(gridTileY - unitTileY);
    if (tileDistance > influenceRadius) goto xn;
    gridCell = Battle_GetAiGridCellRecord(gridContext, (u8)gridTileX, (u8)gridTileY);
    distanceWeight = influenceRadius - tileDistance;
    if (usePrimaryInfluenceChannel != 0) {
        accumulatedInfluence = gridCell[0] + distanceWeight + 1;
        if (accumulatedInfluence > 0xff) accumulatedInfluence = 0xff;
        gridCell[0] = accumulatedInfluence;
    } else {
        accumulatedInfluence = gridCell[1] + distanceWeight + 1;
        if (accumulatedInfluence > 0xff) accumulatedInfluence = 0xff;
        gridCell[1] = accumulatedInfluence;
    }
xn:
    gridTileX++;
xcond:
    if (gridTileX < ((u8 *)gridContext)[8]) goto xb;
    gridTileY++;
ycond:
    if (gridTileY < ((u8 *)gridContext)[9]) goto yb;
}

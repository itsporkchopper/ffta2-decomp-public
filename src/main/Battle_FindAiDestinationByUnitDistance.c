#include "battle_action.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern s32 Unit_IsTileTraversable(u32 unit, s32 tileX, s32 tileY);
extern UnitAiGridCell *Battle_GetAiGridCellRecord(UnitAiRuntime *aiContext, s32 tileX, s32 tileY);
extern s32 abs(s32 x);
extern void Array_SortGridIndicesByMode(UnitAiRuntime *aiContext, s32 k, u32 n);
extern void Array_GetSortedGridCoordinates(UnitAiRuntime *aiContext, s32 sortedIndex, u8 *tileXOut, u8 *tileYOut);
extern s32 Battle_ClassifyUnitAiTileReachability(UnitAiRuntime *aiContext, s32 tileX, s32 tileY);
extern s32 Battle_FindUnitReachableDestinationTowardTile(UnitAiRuntime *aiRuntime, s32 targetTileX, s32 targetTileY, u8 *destinationXOut, u8 *destinationYOut);
s32 Battle_FindAiDestinationByUnitDistance(UnitAiRuntime *aiContext, u32 referenceUnit, u8 *destinationTileOut)
{
    UnitAiTileIndexList *tileIndexList;
    u16 *cnt;
    s32 tileDistance;
    s32 yy;
    s32 x;
    s32 y;
    UnitAiGridCell *e;
    s32 ys;
    s32 dy;
    u8 pr[2];
    s32 reachabilityClass;
    u32 xb;
    if ((aiContext->controlFlags & UNIT_AI_CONTROL_MOVEMENT) == 0 || destinationTileOut == 0) return 0;
    tileIndexList = &aiContext->tileIndexLists[aiContext->tileListLevel];
    tileIndexList->tileCount = 0;
    pr[1] = Unit_GetBattleSlotProperty(referenceUnit, 0x2e);
    pr[0] = Unit_GetBattleSlotProperty(referenceUnit, 0x2f);
    y = 0;
    goto cy;
by:
    yy = y & 0xff;
    x = 0;
    cnt = &tileIndexList->tileCount;
    goto cx;
bx:
    xb = x & 0xff;
    if (Unit_IsTileTraversable(aiContext->actingUnit, (s8)xb, (s8)yy) != 0) {
        e = Battle_GetAiGridCellRecord(aiContext, x & 0xff, yy);
        tileDistance = abs(pr[1] - x);
        dy = abs(pr[0] - y);
        tileDistance += dy;
        if (tileDistance > 0xff) tileDistance = 0xff;
        e->targetTileScore = tileDistance;
        tileIndexList->tileIndices[tileIndexList->tileCount++] = aiContext->gridWidthTiles * yy + (x & 0xff);
    }
    x++;
cx:
    if (x < aiContext->gridWidthTiles) goto bx;
    y++;
cy:
    if (y < aiContext->gridHeightTiles) goto by;
    if (tileIndexList->tileCount == 0) return 0;
    Array_SortGridIndicesByMode(aiContext, 7, 0);
    x = 0xff;
    y = x;
    yy = 0;
    goto cd;
bd:
    Array_GetSortedGridCoordinates(aiContext, yy, &pr[1], &pr[0]);
    reachabilityClass = Battle_ClassifyUnitAiTileReachability(aiContext, pr[1], pr[0]);
    switch (reachabilityClass) {
    case 2:
        if (y == 0xff) return 0;
        break;
    case 0:
        destinationTileOut[0] = pr[1];
        destinationTileOut[1] = pr[0];
        return 1;
    case 1:
        y = pr[1];
        x = pr[0];
        break;
    }
    yy++;
cd:
    if (yy >= tileIndexList->tileCount) goto ex;
    if (y == 0xff) goto bd;
ex:
    if (y == 0xff) return 0;
    return Battle_FindUnitReachableDestinationTowardTile(aiContext, y, x, destinationTileOut, destinationTileOut + 1);
}

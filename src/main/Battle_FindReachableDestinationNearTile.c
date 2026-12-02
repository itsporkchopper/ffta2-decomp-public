#include "battle_action.h"
#pragma opt_common_subs off
#pragma opt_loop_invariants off

extern void Array_SortRecordsWithWorkspace(void *, void *, s32, s32, void *);
extern void Array_GetSortedGridCoordinates(UnitAiRuntime *, s32, u8 *, u8 *);
extern s32 Battle_FindUnitReachableDestinationTowardTile(UnitAiRuntime *, s32, s32, u8 *, u8 *);
extern s32 Array_CompareGridIndicesByManhattanDistance();

s32 Battle_FindReachableDestinationNearTile(UnitAiRuntime *aiContext, u8 targetTileX, u8 targetTileY, u32 *destinationXOut, u32 *destinationYOut)
{
    UnitAiTileIndexList *tileList;
    s32 x, y, k;
    u8 sortWorkspace[0x64];
    u8 tileCoords[4];
    aiContext->distanceOriginTileX = targetTileX;
    aiContext->distanceOriginTileY = targetTileY;
    tileList = &aiContext->tileIndexLists[aiContext->tileListLevel];
    tileList->tileCount = aiContext->gridWidthTiles * aiContext->gridHeightTiles;
    y = 0;
    goto ycond;
ybody:
    x = 0;
    goto xcond;
xbody:
    tileList->tileIndices[tileList->tileCount++] = aiContext->gridWidthTiles * (u8)y + (u8)x;
    x++;
xcond:
    if (x < aiContext->gridWidthTiles) goto xbody;
    y++;
ycond:
    if (y < aiContext->gridHeightTiles) goto ybody;
    Array_SortRecordsWithWorkspace(sortWorkspace, tileList, 2, tileList->tileCount, Array_CompareGridIndicesByManhattanDistance);
    k = 0;
    goto kcond;
kbody:
    Array_GetSortedGridCoordinates(aiContext, k, &tileCoords[1], &tileCoords[0]);
    if (Battle_FindUnitReachableDestinationTowardTile(aiContext, tileCoords[1], tileCoords[0], &tileCoords[3], &tileCoords[2]) != 0) {
        *destinationXOut = tileCoords[3];
        *destinationYOut = tileCoords[2];
        return 1;
    }
    k++;
kcond:
    if (k < tileList->tileCount) goto kbody;
    return 0;
}

#include "battle_action.h"
#pragma opt_common_subs off
extern s32 abs(s32 x);
s32 Array_CompareGridIndicesByManhattanDistance(u16 *leftIndexPtr, u16 *rightIndexPtr)
{
    UnitAiRuntime *aiRuntime;
    s32 rightIndex;
    s32 rightDistance;
    s32 cx;
    s32 cy;
    s32 bx;
    s32 gridWidth;
    s32 by;
    s32 leftDistance;
    s8 leftColumn;
    s32 leftIndex;
    s8 leftRow;
    leftIndex = *leftIndexPtr;
    rightIndex = *rightIndexPtr;
    aiRuntime = gBattleCurrentUnitAiRuntime[0];
    gridWidth = aiRuntime->gridWidthTiles;
    leftColumn = leftIndex % gridWidth;
    leftRow = leftIndex / gridWidth;
    bx = (rightIndex % gridWidth) << 24;
    by = (rightIndex / gridWidth) << 24;
    if (leftColumn == (bx >> 24) && leftRow == (by >> 24)) return 0;
    cy = aiRuntime->distanceOriginTileY;
    cx = aiRuntime->distanceOriginTileX;
    leftDistance = abs(cx - leftColumn) + abs(cy - leftRow);
    rightDistance = abs(cx - (bx >> 24)) + abs(cy - (by >> 24));
    if (leftDistance < rightDistance) return -1;
    if (leftDistance > rightDistance) return 1;
    cy = aiRuntime->sourceTileY;
    cx = aiRuntime->sourceTileX;
    leftDistance = abs(cx - leftColumn) + abs(cy - leftRow);
    rightDistance = abs(cx - (bx >> 24)) + abs(cy - (by >> 24));
    if (leftDistance < rightDistance) return -1;
    return leftDistance > rightDistance;
}

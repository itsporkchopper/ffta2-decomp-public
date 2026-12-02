#include "battle_action.h"
#pragma opt_propagation off
extern s32 abs(s32 x);
extern s32 Array_CompareGridIndicesByRandomKey(void *left, void *right);
s32 Array_CompareGridIndicesByDistanceDescending(void *left, void *right)
{
    u16 *leftIndexPtr = left;
    u16 *rightIndexPtr = right;
    UnitAiRuntime *aiRuntime;
    s32 leftIndex;
    s32 leftDistance;
    s32 rightDistance;
    s32 rightIndex;
    s8 leftColumn;
    s8 leftRow;
    u8 originX;
    u8 originY;
    s32 gridWidth;
    aiRuntime = gBattleCurrentUnitAiRuntime[0];
    leftIndex = *leftIndexPtr;
    gridWidth = aiRuntime->gridWidthTiles;
    leftColumn = leftIndex % gridWidth;
    leftRow = leftIndex / gridWidth;
    originX = aiRuntime->distanceOriginTileX;
    originY = aiRuntime->distanceOriginTileY;
    rightIndex = *rightIndexPtr;
    leftDistance = abs(leftColumn - originX) + abs(leftRow - originY);
    rightDistance = abs((s8)(rightIndex % gridWidth) - originX) + abs((s8)(rightIndex / gridWidth) - originY);
    if (leftDistance > rightDistance) return -1;
    if (leftDistance < rightDistance) return 1;
    return Array_CompareGridIndicesByRandomKey(leftIndexPtr, rightIndexPtr);
}

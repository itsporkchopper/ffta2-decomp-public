#include "battle_action.h"
#pragma opt_propagation off
extern s32 Array_CompareGridIndicesByPrimaryInfluenceAscendingViaDifference(void *left, void *right);
extern s32 Array_CompareGridIndicesByPrimaryInfluenceAscending(void *left, void *right);
extern s32 Array_CompareGridIndicesByRandomKey(void *left, void *right);
s32 Array_CompareGridIndicesByEvaluationDescending(void *left, void *right)
{
    u16 *leftIndexPtr = left;
    u16 *rightIndexPtr = right;
    UnitAiGridCell *leftRecord = &gBattleCurrentUnitAiRuntime[0]->gridCells[*leftIndexPtr];
    UnitAiGridCell *rightRecord = &gBattleCurrentUnitAiRuntime[0]->gridCells[*rightIndexPtr];
    s32 tieBreakResult;
    if (leftRecord->targetTileScore > rightRecord->targetTileScore) return -1;
    if (leftRecord->targetTileScore < rightRecord->targetTileScore) return 1;
    tieBreakResult = Array_CompareGridIndicesByPrimaryInfluenceAscendingViaDifference(leftIndexPtr, rightIndexPtr);
    if (tieBreakResult != 0) return tieBreakResult;
    tieBreakResult = Array_CompareGridIndicesByPrimaryInfluenceAscending(leftIndexPtr, rightIndexPtr);
    if (tieBreakResult != 0) return tieBreakResult;
    return Array_CompareGridIndicesByRandomKey(leftIndexPtr, rightIndexPtr);
}

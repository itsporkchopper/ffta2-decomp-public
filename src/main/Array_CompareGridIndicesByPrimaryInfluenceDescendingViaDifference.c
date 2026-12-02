#include "battle_action.h"
extern s32 Array_CompareGridIndicesByRandomKey(void *left, void *right);
s32 Array_CompareGridIndicesByPrimaryInfluenceDescendingViaDifference(void *left, void *right)
{
    u16 *leftIndexPtr = left;
    u16 *rightIndexPtr = right;
    UnitAiRuntime *battleCurrentUnitAiRuntime = gBattleCurrentUnitAiRuntime[0];
    UnitAiGridCell *leftRecord = &battleCurrentUnitAiRuntime->gridCells[*leftIndexPtr];
    UnitAiGridCell *rightRecord = &battleCurrentUnitAiRuntime->gridCells[*rightIndexPtr];
    s32 leftSecondaryMinusPrimary = leftRecord->secondaryInfluence - leftRecord->primaryInfluence;
    s32 leftSecondaryMinusRightPrimary = leftRecord->secondaryInfluence - rightRecord->primaryInfluence;
    if (leftSecondaryMinusPrimary < leftSecondaryMinusRightPrimary) return -1;
    if (leftSecondaryMinusPrimary > leftSecondaryMinusRightPrimary) return 1;
    return Array_CompareGridIndicesByRandomKey(leftIndexPtr, rightIndexPtr);
}

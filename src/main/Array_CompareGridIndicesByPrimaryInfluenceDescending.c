#include "battle_action.h"
#pragma opt_propagation off
extern s32 Array_CompareGridIndicesByRandomKey(void *left, void *right);
s32 Array_CompareGridIndicesByPrimaryInfluenceDescending(void *left, void *right)
{
    u16 *leftIndexPtr = left;
    u16 *rightIndexPtr = right;
    UnitAiGridCell *leftRecord = &gBattleCurrentUnitAiRuntime[0]->gridCells[*leftIndexPtr];
    UnitAiGridCell *rightRecord = &gBattleCurrentUnitAiRuntime[0]->gridCells[*rightIndexPtr];
    if (leftRecord->primaryInfluence > rightRecord->primaryInfluence) return -1;
    if (leftRecord->primaryInfluence < rightRecord->primaryInfluence) return 1;
    return Array_CompareGridIndicesByRandomKey(leftIndexPtr, rightIndexPtr);
}

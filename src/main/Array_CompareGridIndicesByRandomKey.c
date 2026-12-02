#include "battle_action.h"
#pragma opt_propagation off
s32 Array_CompareGridIndicesByRandomKey(void *left, void *right)
{
    u16 *leftIndexPtr = left;
    u16 *rightIndexPtr = right;
    UnitAiGridCell *leftRecord = &gBattleCurrentUnitAiRuntime[0]->gridCells[*leftIndexPtr];
    UnitAiGridCell *rightRecord = &gBattleCurrentUnitAiRuntime[0]->gridCells[*rightIndexPtr];
    if (leftRecord->randomKey < rightRecord->randomKey) return -1;
    if (leftRecord->randomKey > rightRecord->randomKey) return 1;
    return 0;
}

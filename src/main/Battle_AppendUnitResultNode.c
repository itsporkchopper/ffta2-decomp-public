#include "battle_action.h"

extern void *Mem_AllocHeap5Tail(u32);
extern void MI_CpuFill8(void *, u32, u32);
extern u32 List_Count(void *);
extern void *List_Append(void *, void *);

BattleUnitResult *Battle_AppendUnitResultNode(BattleActionResult *actionResultNode, s32 appendToSelfEffectList, s32 appendToReactionList)
{
    BattleUnitResult *unitResultNode = Mem_AllocHeap5Tail(0x17c);
    MI_CpuFill8(unitResultNode, 0, 0x17c);
    if (appendToSelfEffectList != 0) {
        unitResultNode->listIndex = List_Count(actionResultNode->selfEffectUnitResults);
        actionResultNode->selfEffectUnitResults = List_Append(actionResultNode->selfEffectUnitResults, unitResultNode);
    } else if (appendToReactionList != 0) {
        unitResultNode->listIndex = List_Count(actionResultNode->reactionUnitResults);
        actionResultNode->reactionUnitResults = List_Append(actionResultNode->reactionUnitResults, unitResultNode);
    } else {
        unitResultNode->listIndex = List_Count(actionResultNode->primaryUnitResults);
        actionResultNode->primaryUnitResults = List_Append(actionResultNode->primaryUnitResults, unitResultNode);
    }
    return unitResultNode;
}

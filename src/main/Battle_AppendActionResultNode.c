#include "battle_action.h"

extern void *Mem_AllocHeap5Tail(u32);
extern void MI_CpuFill8(void *, u32, u32);
extern u32 List_Count(void *);
extern void *List_Append(void *, void *);

BattleActionResult *Battle_AppendActionResultNode(BattleActionList *resultListOwner)
{
    BattleActionResult *actionResultNode = Mem_AllocHeap5Tail(0x48);
    MI_CpuFill8(actionResultNode, 0, 0x48);
    actionResultNode->listIndex = List_Count(resultListOwner->actionResults);
    resultListOwner->actionResults = List_Append(resultListOwner->actionResults, actionResultNode);
    return actionResultNode;
}

#include "battle_action.h"
extern s32 List_ContainsNode(void *listHead, void *node);
extern void *List_Remove(void *listHead, void *node);
extern void Mem_Free(void *ptr);
void Battle_ReleaseUnitResultNode(BattleActionResult *actionResultNode, BattleUnitResult *unitResultNode)
{
    if (List_ContainsNode(actionResultNode->selfEffectUnitResults, unitResultNode) != 0) {
        actionResultNode->selfEffectUnitResults = List_Remove(actionResultNode->selfEffectUnitResults, unitResultNode);
    } else if (List_ContainsNode(actionResultNode->reactionUnitResults, unitResultNode) != 0) {
        actionResultNode->reactionUnitResults = List_Remove(actionResultNode->reactionUnitResults, unitResultNode);
    } else {
        actionResultNode->primaryUnitResults = List_Remove(actionResultNode->primaryUnitResults, unitResultNode);
    }
    Mem_Free(unitResultNode);
}

#include "battle_action.h"
extern void Battle_ReleaseUnitResultNode(BattleActionResult *actionResultNode, BattleUnitResult *unitResultNode);
extern void *List_Remove(void *listHead, void *node);
extern void Mem_Free(void *ptr);
void Battle_ReleaseActionResultNode(BattleActionList *resultListOwner, BattleActionResult *actionResultNode)
{
    BattleUnitResult *unitResultNode;
    unitResultNode = actionResultNode->selfEffectUnitResults;
    goto c1;
b1: Battle_ReleaseUnitResultNode(actionResultNode, unitResultNode);
    unitResultNode = actionResultNode->selfEffectUnitResults;
c1: if (unitResultNode != 0) goto b1;
    unitResultNode = actionResultNode->primaryUnitResults;
    goto c2;
b2: Battle_ReleaseUnitResultNode(actionResultNode, unitResultNode);
    unitResultNode = actionResultNode->primaryUnitResults;
c2: if (unitResultNode != 0) goto b2;
    unitResultNode = actionResultNode->reactionUnitResults;
    goto c3;
b3: Battle_ReleaseUnitResultNode(actionResultNode, unitResultNode);
    unitResultNode = actionResultNode->reactionUnitResults;
c3: if (unitResultNode != 0) goto b3;
    resultListOwner->actionResults = List_Remove(resultListOwner->actionResults, actionResultNode);
    Mem_Free(actionResultNode);
}

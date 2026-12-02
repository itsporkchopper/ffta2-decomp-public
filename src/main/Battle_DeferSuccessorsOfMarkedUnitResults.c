#include "battle_action.h"

extern BattleUnitResult *Battle_GetPrimaryActionUnitList(BattleActionResult *);
extern BattleUnitResult *Battle_GetNextActionUnitEntry(BattleActionResult *, BattleUnitResult *);
extern void *List_Remove(void *, void *);
extern void *List_Append(void *, void *);

void Battle_DeferSuccessorsOfMarkedUnitResults(BattleActionResult *actionResultNode)
{
    BattleActionResult *resultNode;
    BattleUnitResult *unitResultNode;
    BattleUnitResult *deferredList;
    BattleUnitResult *nextUnitResultNode;
    resultNode = actionResultNode;
    deferredList = 0;
    unitResultNode = Battle_GetPrimaryActionUnitList(resultNode);
    goto cond;
body:
    nextUnitResultNode = Battle_GetNextActionUnitEntry(resultNode, unitResultNode);
    if (unitResultNode->reflectionRequested && nextUnitResultNode != 0) {
        resultNode->primaryUnitResults = List_Remove(resultNode->primaryUnitResults, nextUnitResultNode);
        deferredList = List_Append(deferredList, nextUnitResultNode);
        nextUnitResultNode = Battle_GetNextActionUnitEntry(resultNode, unitResultNode);
    }
    unitResultNode = nextUnitResultNode;
cond:
    if (unitResultNode != 0) goto body;
    if (deferredList == 0) return;
    deferredList->deferredGroupStart = 1;
    resultNode->primaryUnitResults = List_Append(resultNode->primaryUnitResults, deferredList);
}

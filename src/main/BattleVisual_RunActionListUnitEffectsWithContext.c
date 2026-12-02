#include "types.h"
typedef struct { u8 pad[0xc000 + 0x90c]; void *taskContext; } TaskBattleContextPrefixView;
#include "battle_action.h"
extern void BattleVisual_BeginPresentationContext(TaskBattleContextPrefixView *, s32, void *);
extern BattleActionResult *Battle_GetActionResultList(BattleActionList *);
extern BattleActionResult *Battle_GetNextActionResultNode(BattleActionList *, BattleActionResult *);
extern void BattleVisual_RunActionListUnitEffects(TaskBattleContextPrefixView *, BattleActionResult *, s32);
extern void BattleVisual_EndPresentationContext(TaskBattleContextPrefixView *, void *, s32, s32, s32);
void BattleVisual_RunActionListUnitEffectsWithContext(TaskBattleContextPrefixView *battleContext, BattleActionList *actionList)
{
    BattleActionResult *actionResultNode;
    BattleVisual_BeginPresentationContext(battleContext, 0, battleContext->taskContext);
    actionResultNode = Battle_GetActionResultList(actionList);
    goto c1;
b1:
    if (actionResultNode->actionPresentationMode == 2) {
        BattleVisual_RunActionListUnitEffects(battleContext, actionResultNode, 1);
    }
    actionResultNode = Battle_GetNextActionResultNode(actionList, actionResultNode);
c1:
    if (actionResultNode != 0) goto b1;
    BattleVisual_EndPresentationContext(battleContext, battleContext->taskContext, 0, 0, 1);
}

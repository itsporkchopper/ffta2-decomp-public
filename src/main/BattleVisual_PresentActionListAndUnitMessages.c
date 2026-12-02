#pragma opt_common_subs off
#include "battle_context.h"
#include "battle_action.h"
extern BattleActionResult *Battle_GetActionResultList(BattleActionList *);
extern u32 Battle_GetActionNotificationList(BattleActionList *);
extern void BattleVisual_BeginPresentationContext(BattleContext *, u32, BattleTask *);
extern void Unit_GetTilePosition(u32, u8 *, u8 *);
extern s32 Dir_FromDelta(s32, s32);
extern void UnitActor_QueueTurnByUnit(u32, s32, s32);
extern BattleContext *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(void *, u32);
extern void UnitActor_QueueAnimationByUnit(u32, s32, s32, s32, s32);
extern void Unit_SetBattleDirectionIfAllowed(u32, s32);
extern void BattleVisual_RunActionListPresentations(BattleContext *, BattleActionList *);
extern void Battle_RefreshUnitDerivedProperties(void);
extern void BattleVisual_EndPresentationContext(BattleContext *, BattleTask *, u32, u32, u32);
extern void BattleMapObject_RefreshAuxPlayback(void *);
extern void UnitActorManager_QueueMarkedActorFadeIns(void *);
extern s32 EventMessage_IsUnitEligibleForGroup51MessageThunk(u32, u32);
extern void EventMessage_StartActionListGroup51UnitMessageTask(u32, u32);
extern s32 EventMessage_IsUnitMessageTaskAbsent(void);
extern void BattleVisual_RunMessageAndUnitSummaryList(u32, BattleTask *);
void BattleVisual_PresentActionListAndUnitMessages(BattleContext *battleContext, BattleActionList *actionList, u32 c, u32 d)
{
    BattleActionResult *actionResultNode;
    s32 facingDirection;
    u8 resultUnitTileX, resultUnitTileY, presentationUnitTileX, presentationUnitTileY;
    Battle_GetActionResultList(actionList);
    BattleVisual_BeginPresentationContext(battleContext, actionList->initialAbilityId, battleContext->task);
    if (actionList->presentationUnit != 0) {
        actionResultNode = Battle_GetActionResultList(actionList);
        if (actionResultNode != 0) {
            Unit_GetTilePosition(actionResultNode->actingUnit, &resultUnitTileX, &resultUnitTileY);
            Unit_GetTilePosition(actionList->presentationUnit, &presentationUnitTileX, &presentationUnitTileY);
            facingDirection = Dir_FromDelta((s8)(resultUnitTileX - presentationUnitTileX), (s8)(resultUnitTileY - presentationUnitTileY));
            UnitActor_QueueTurnByUnit(actionList->presentationUnit, facingDirection, 4);
            goto c1;
b1:
            battleContext->task->yield(1);
c1:
            if (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, actionList->presentationUnit) == 0) goto b1;
            UnitActor_QueueAnimationByUnit(actionList->presentationUnit, 7, facingDirection, 0, 0);
            goto c2;
b2:
            battleContext->task->yield(1);
c2:
            if (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, actionList->presentationUnit) == 0) goto b2;
            Unit_SetBattleDirectionIfAllowed(actionList->presentationUnit, facingDirection);
            battleContext->task->yield(4);
        }
    }
    BattleVisual_RunActionListPresentations(battleContext, actionList);
    Battle_RefreshUnitDerivedProperties();
    BattleVisual_EndPresentationContext(battleContext, battleContext->task, c, d, 0);
    BattleMapObject_RefreshAuxPlayback(battleContext->mapObjectManager);
    UnitActorManager_QueueMarkedActorFadeIns(&battleContext->actorManager);
    actionResultNode = Battle_GetActionResultList(actionList);
    if (actionResultNode != 0) {
        u32 commandId = actionResultNode->descriptor.commandId;
        if (commandId != 0 && commandId != 0xc) {
            if (EventMessage_IsUnitEligibleForGroup51MessageThunk(actionResultNode->actingUnit, (u8)commandId) != 0) {
                EventMessage_StartActionListGroup51UnitMessageTask(actionResultNode->actingUnit, (u8)actionResultNode->descriptor.commandId);
                goto c3;
b3:
                Battle_GetContext()->task->yield(1);
c3:
                if (EventMessage_IsUnitMessageTaskAbsent() == 0) goto b3;
            }
        }
    }
    BattleVisual_RunMessageAndUnitSummaryList(Battle_GetActionNotificationList(actionList), battleContext->task);
}

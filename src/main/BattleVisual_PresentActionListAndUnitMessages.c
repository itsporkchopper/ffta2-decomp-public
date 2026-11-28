#pragma opt_common_subs off
#include "types.h"
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } ActionListPresentationYieldContextView;
typedef struct { u8 pad[0xc90c]; ActionListPresentationYieldContextView *yieldContext; } ActionListPresentationBattleContextPrefixView;
typedef struct { u8 pad[0x10]; u32 presentationUnit; u8 pad2[0x8]; u16 initialAbilityId; } ActionListPresentationInputPrefixView;
typedef struct { u8 pad[0x12]; u16 lo : 3; u16 commandId : 5; u16 hi : 8; u8 pad3[0x24]; u32 actingUnit; } ActionListMessageResultPrefixView;
extern ActionListMessageResultPrefixView *Battle_GetActionResultList(void *);
extern u32 Battle_GetActionNotificationList(void *);
extern void BattleVisual_BeginPresentationContext(ActionListPresentationBattleContextPrefixView *, u32, ActionListPresentationYieldContextView *);
extern void Unit_GetTilePosition(u32, u8 *, u8 *);
extern s32 Dir_FromDelta(s32, s32);
extern void UnitActor_QueueTurnByUnit(u32, s32, s32);
extern s32 Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(void *, u32);
extern void UnitActor_QueueAnimationByUnit(u32, s32, s32, s32, s32);
extern void Unit_SetBattleDirectionIfAllowed(u32, s32);
extern void BattleVisual_RunActionListPresentations(ActionListPresentationBattleContextPrefixView *, void *);
extern void Battle_RefreshUnitDerivedProperties(void);
extern void BattleVisual_EndPresentationContext(ActionListPresentationBattleContextPrefixView *, ActionListPresentationYieldContextView *, u32, u32, u32);
extern void BattleMapObject_RefreshAuxPlayback(void *);
extern void UnitActorManager_QueueMarkedActorFadeIns(void *);
extern s32 EventMessage_IsUnitEligibleForGroup51MessageThunk(u32, u32);
extern void EventMessage_StartActionListGroup51UnitMessageTask(u32, u32);
extern s32 EventMessage_IsUnitMessageTaskAbsent(void);
extern void BattleVisual_RunMessageAndUnitSummaryList(u32, ActionListPresentationYieldContextView *);
void BattleVisual_PresentActionListAndUnitMessages(ActionListPresentationBattleContextPrefixView *battleContext, ActionListPresentationInputPrefixView *actionList, u32 c, u32 d)
{
    ActionListMessageResultPrefixView *actionResultNode;
    s32 facingDirection;
    u8 resultUnitTileX, resultUnitTileY, presentationUnitTileX, presentationUnitTileY;
    Battle_GetActionResultList(actionList);
    BattleVisual_BeginPresentationContext(battleContext, actionList->initialAbilityId, battleContext->yieldContext);
    if (actionList->presentationUnit != 0) {
        actionResultNode = Battle_GetActionResultList(actionList);
        if (actionResultNode != 0) {
            Unit_GetTilePosition(actionResultNode->actingUnit, &resultUnitTileX, &resultUnitTileY);
            Unit_GetTilePosition(actionList->presentationUnit, &presentationUnitTileX, &presentationUnitTileY);
            facingDirection = Dir_FromDelta((s8)(resultUnitTileX - presentationUnitTileX), (s8)(resultUnitTileY - presentationUnitTileY));
            UnitActor_QueueTurnByUnit(actionList->presentationUnit, facingDirection, 4);
            goto c1;
b1:
            battleContext->yieldContext->yieldCallback(1);
c1:
            if (UnitActor_IsQueueEmptyByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, actionList->presentationUnit) == 0) goto b1;
            UnitActor_QueueAnimationByUnit(actionList->presentationUnit, 7, facingDirection, 0, 0);
            goto c2;
b2:
            battleContext->yieldContext->yieldCallback(1);
c2:
            if (UnitActor_IsQueueEmptyByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, actionList->presentationUnit) == 0) goto b2;
            Unit_SetBattleDirectionIfAllowed(actionList->presentationUnit, facingDirection);
            battleContext->yieldContext->yieldCallback(4);
        }
    }
    BattleVisual_RunActionListPresentations(battleContext, actionList);
    Battle_RefreshUnitDerivedProperties();
    BattleVisual_EndPresentationContext(battleContext, battleContext->yieldContext, c, d, 0);
    BattleMapObject_RefreshAuxPlayback((u8 *)battleContext + 0x328 + 0xc400);
    UnitActorManager_QueueMarkedActorFadeIns((u8 *)battleContext + 0x1b8 + 0x9c00);
    actionResultNode = Battle_GetActionResultList(actionList);
    if (actionResultNode != 0) {
        u32 commandId = actionResultNode->commandId;
        if (commandId != 0 && commandId != 0xc) {
            if (EventMessage_IsUnitEligibleForGroup51MessageThunk(actionResultNode->actingUnit, (u8)commandId) != 0) {
                EventMessage_StartActionListGroup51UnitMessageTask(actionResultNode->actingUnit, (u8)actionResultNode->commandId);
                goto c3;
b3:
                ((ActionListPresentationBattleContextPrefixView *)Battle_GetContext())->yieldContext->yieldCallback(1);
c3:
                if (EventMessage_IsUnitMessageTaskAbsent() == 0) goto b3;
            }
        }
    }
    BattleVisual_RunMessageAndUnitSummaryList(Battle_GetActionNotificationList(actionList), battleContext->yieldContext);
}

#include "battle_context.h"
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } ReactionPresentationYieldContextView;
typedef struct { u8 pad[0xc000 + 0x90c]; ReactionPresentationYieldContextView *yieldContext; } ReactionPresentationBattleContextPrefixView;
#include "battle_action.h"
extern void BattleVisual_QueueIndicatorAboveUnit(u32, s32);
extern void UnitActor_QueueAnimationByUnit(u32, s32, s32, s32, s32);
extern BattleContext *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(s32, u32);
extern void Sound_PlayBattleEffect(s32);
extern void BattleVisual_QueueActionValueIndicatorAndWait(ReactionPresentationBattleContextPrefixView *, BattleActionResult *);
extern s32 Efx_RequestReactionPresentationResource(u32 selector, u32 fallbackSequenceResourceIndex);
extern s32 Efx_RequestMagicResource(u32 magicResourceId, u32 sequenceResourceIndex);
extern void UnitActor_LockAlphaFactorByUnit(u32);
extern void UnitActor_UnlockAlphaFactorByUnit(u32);
extern void Efx_WaitForHandleReadyOrAbsent(s32, void *);
extern s32 Unit_GetProperty(u32, s32);
extern void EfxPool_CreateInstanceWithUnitSlot(s32, s32);
extern s32 UnitActor_FindByUnit(s32, u32);
extern void UnitActor_SetHideMark(s32, s32);
extern void Efx_RequestHandleRelease(s32);
extern void Efx_WaitForHandleFinishedOrAbsent(s32, void *);
void BattleVisual_RunReactionAbilityPresentation(ReactionPresentationBattleContextPrefixView *battleContext, BattleActionResult *actionResult)
{
    s32 indicatorId;
    s32 effectHandle;
    switch (actionResult->reactionAbilityId) {
    case 0x336: case 0x337: case 0x338: case 0x348:
        switch (actionResult->reactionAbilityId) {
        case 0x336: indicatorId = 0x11; break;
        case 0x337: indicatorId = 0x23; break;
        case 0x338: indicatorId = 0x17; break;
        case 0x348: indicatorId = 0x46; break;
        }
        BattleVisual_QueueIndicatorAboveUnit(actionResult->actingUnit, indicatorId);
        return;
    case 0x344: case 0x346: case 0x34a: case 0x34c:
        if (actionResult->reactionAbilityId == 0x34a) {
            UnitActor_QueueAnimationByUnit(actionResult->actingUnit, 0x19, actionResult->facingDirection, 2, 0);
            do {
                battleContext->yieldContext->yieldCallback(1);
            } while (UnitActor_IsQueueEmptyByUnit((s32)&Battle_GetContext()->actorManager, actionResult->actingUnit) == 0);
        }
        Sound_PlayBattleEffect(0x50);
        BattleVisual_QueueActionValueIndicatorAndWait(battleContext, actionResult);
        return;
    case 0x341: case 0x343: case 0x34b:
        switch (actionResult->reactionAbilityId) {
        case 0x341:
            effectHandle = Efx_RequestReactionPresentationResource(0, (u32)actionResult);
            UnitActor_QueueAnimationByUnit(actionResult->actingUnit, actionResult->actorStateAnimationId, actionResult->facingDirection, 2, 0);
            break;
        case 0x343:
            effectHandle = Efx_RequestReactionPresentationResource(1, (u32)actionResult);
            UnitActor_QueueAnimationByUnit(actionResult->actingUnit, actionResult->actorStateAnimationId, actionResult->facingDirection, 2, 0);
            UnitActor_LockAlphaFactorByUnit(actionResult->actingUnit);
            break;
        case 0x34b:
            effectHandle = Efx_RequestReactionPresentationResource(2, (u32)actionResult);
            UnitActor_QueueAnimationByUnit(actionResult->actingUnit, actionResult->actorStateAnimationId, actionResult->facingDirection, 2, 0);
            UnitActor_LockAlphaFactorByUnit(actionResult->actingUnit);
            break;
        case 0x344:
            effectHandle = Efx_RequestMagicResource(0x50, 1);
            UnitActor_QueueAnimationByUnit(actionResult->actingUnit, actionResult->actorStateAnimationId, actionResult->facingDirection, 2, 0);
            break;
        }
        Efx_WaitForHandleReadyOrAbsent(effectHandle, battleContext->yieldContext);
        EfxPool_CreateInstanceWithUnitSlot(effectHandle, Unit_GetProperty(actionResult->actingUnit, 2) & 0xff);
        if (actionResult->reactionAbilityId == 0x34b) {
            battleContext->yieldContext->yieldCallback(0x82);
            BattleVisual_QueueIndicatorAboveUnit(actionResult->actingUnit, 0x1b);
            battleContext->yieldContext->yieldCallback(0x82);
            UnitActor_SetHideMark(UnitActor_FindByUnit((s32)&Battle_GetContext()->actorManager, actionResult->actingUnit), 1);
            Efx_RequestHandleRelease(effectHandle);
            UnitActor_UnlockAlphaFactorByUnit(actionResult->actingUnit);
        } else {
            Efx_WaitForHandleFinishedOrAbsent(effectHandle, battleContext->yieldContext);
        }
        do {
            battleContext->yieldContext->yieldCallback(1);
        } while (UnitActor_IsQueueEmptyByUnit((s32)&Battle_GetContext()->actorManager, actionResult->actingUnit) == 0);
        switch (actionResult->reactionAbilityId) {
        case 0x344:
        case 0x34a:
            Sound_PlayBattleEffect(0x50);
            BattleVisual_QueueActionValueIndicatorAndWait(battleContext, actionResult);
            break;
        case 0x343:
            BattleVisual_QueueIndicatorAboveUnit(actionResult->actingUnit, 0x13);
            break;
        case 0x341:
            BattleVisual_QueueIndicatorAboveUnit(actionResult->actingUnit, 0x12);
            break;
        case 0x342:
        case 0x345: case 0x346: case 0x347: case 0x348: case 0x349:
            break;
        }
        return;
    default:
        return;
    }
}

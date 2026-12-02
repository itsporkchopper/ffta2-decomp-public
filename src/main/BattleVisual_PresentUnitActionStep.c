#include "ability_data.h"
#include "battle_action.h"

typedef struct {
    u8 pad[8]; u8 *preparedResources; BattleActionResult *actionContext; u32 arrowCurveData; u32 battleContext; u32 effectHandle; u8 pad2[4]; u16 itemId; s8 stepIndex; s8 processedUnitStepCount; s16 unitStepAttemptCount; u8 pad3[2]; u32 stateFlags;
} UnitActionStepStateAccess;
typedef struct { u8 pad[8]; u16 soundId; u16 alternateSoundId; } ItemEffectSoundsAccess;

extern u32 Battle_GetUnitBySlotIndex(u32 unitSlotIndex);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern BattleUnitResult *BattleVisual_FindUnitLink(BattleActionResult *actionContext, u32 unit, s32 startIndex);
extern BattleUnitResult *Battle_GetFallbackActionUnitList(BattleActionResult *actionContext);
extern u32 BattleVisual_GetEffectiveAbilityId(BattleActionResult *actionContext);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern void BattleVisual_CreateTrackedUnitEffect(UnitActionStepStateAccess *visualState, u32 unit);
extern s32 BattleVisual_ShouldPresentMotionPhaseFirst(void *steps, s32 stepCount);
extern void BattleVisual_QueueUnitValueIndicators(u32 unit, void *step, u32 referenceUnit);
extern s32 BattleVisual_ApplyUnitVisualStateRecord(u32 battleContext, u32 unit, u32 referenceUnit, void *step, u32 e, void *stateChangeFlagsOut, u32 g, u32 animationId);
extern s32 Ability_HasSelfEffectOperation0EWithZeroArgument(u32 abilityId);
extern void UnitActor_QueueFadeByUnit(u32 unit, u32 stepCount, u32 fadeOut);
extern void BattleVisual_QueueIndicatorAboveUnit(u32 unit, u32 indicatorKind);
extern void BattleVisual_StartItemEffectSequence(UnitActionStepStateAccess *visualState, u32 referenceUnitSlot, u32 unitSlot, BattleUnitResultStep *step);
extern ItemEffectSoundsAccess *BattleVisual_FindItemEffectResourceEntry(u32 itemId, u8 *itemEffectTable);
extern void Sound_PlayBattleEffect(u32 soundId);
extern void UnitActor_SyncTextureUploadSuppressionToPaletteModeByUnit(u32 unit);
extern void UnitActor_QueuePaletteOverrideUpdateByUnit(u32 unit);
extern void UnitActor_QueueSoundEffectByUnit(u32 unit, u32 soundEffectId, u32 delaySteps);
extern void UnitActor_QueueDisplacementByUnit(u32 unit, s32 targetTileX, s32 targetTileY, s32 c);
extern u32 *Mem_AllocHeap5Tail(u32 byteCount);
extern void UnitActor_QueueDisplacementCallbackByUnit(u32 unit, s32 targetTileX, s32 targetTileY, void *callback, void *callbackContext);
extern void BattleVisual_ApplyDisplacementStepVisuals();
extern void BattleVisual_QueueUnitActionAnimation(u32 referenceUnit, u32 unit, u32 renderSourceUnit, u32 facing, u32 animationId, u32 f, u32 g);
extern void UnitActor_QueueAnimationWaitByUnit(u32 unit);
extern void BattleVisual_QueueActorRenderCopyTransition(UnitActionStepStateAccess *visualState, u32 referenceUnit, u32 referenceActorUnit, u32 copiedActorUnit, u32 flag, u32 direction);
extern void UnitActor_QueueAnimationByUnit(u32 unit, u32 animationId, u32 facing, u32 animationFlags, u32 forceCacheCleanup);
extern s32 BattleVisual_HasScaleChangeSteps(BattleUnitResult *unitLink);
extern void UnitActor_QueueAnimationPreloadByUnit(u32 unit, s32 animationId);
extern s32 BattleVisual_HasCommonTargetEffectRequests(BattleUnitResult *unitLink);
extern void EfxCommon_CreateSingleTargetInstance(u32 unitSlotIndex);
extern void UnitActor_GetEffectAttachmentPosition(u32 unit, s16 *positionOut);
extern void Battle_StartFourPointCameraMove(s32 destinationViewX, s32 destinationViewY, u32 stepCount);

static inline s32 lt255(u32 v) { return v < 0xff; }
static inline s32 tst400(u32 unit) { return (Unit_GetProperty(unit, 8) & 0x400) != 0; }

#pragma opt_loop_invariants off
#pragma opt_propagation off
s32 BattleVisual_PresentUnitActionStep(UnitActionStepStateAccess *visualState, u32 unitSlotIndex, u32 nextUnitSlot, u32 startIndex) {
    s32 phaseOrder[2];
    struct { u32 shrinkingAnimationSwitchRequested; u32 paletteDesaturationUpdateRequested; } stateChangeFlags;
    s16 attachmentPosition[4];
    s32 phaseIndex;
    s32 lastPhaseIndex;
    AbilityVisualEntry *visualDefinition;
    u32 referenceUnitSlot;
    u8 unitSlot;
    BattleUnitResult *unitLink;
    BattleUnitResultStep *step;
    s32 postStepAnimationPending;
    s32 ret = -1;
    s32 entryIndex;
    u32 unit;
    u32 usedFallbackLink;
    BattleUnitResultStep *stepCursor;
    u32 animationId;
    u32 abilityId;

    if (unitSlotIndex == 0) goto tail;
    unit = Battle_GetUnitBySlotIndex(unitSlotIndex);
    MI_CpuFill8(&stateChangeFlags, 0, 8);
    visualState->unitStepAttemptCount = visualState->unitStepAttemptCount + 1;
    unitLink = BattleVisual_FindUnitLink(visualState->actionContext, unit, startIndex);
    usedFallbackLink = 0;
    if (unitLink == 0) {
        if (!(visualState->actionContext->actionResultFlags & 8)) return -1;
        unitLink = Battle_GetFallbackActionUnitList(visualState->actionContext);
        usedFallbackLink = 1;
    }
    abilityId = BattleVisual_GetEffectiveAbilityId(visualState->actionContext);
    if (visualState->actionContext->actingUnit == unitLink->unit) visualState->stateFlags |= 0x10;
    if (!(unitLink->presentationCount > visualState->stepIndex)) goto after;
    visualDefinition = SystemData_GetAbilityVisualEntry(abilityId);
    if (visualState->actionContext->actingUnit != 0) referenceUnitSlot = Unit_GetProperty(visualState->actionContext->actingUnit, 2) & 0xff;
    unitSlot = Unit_GetProperty(unit, 2);
    stepCursor = &unitLink->steps[visualState->stepIndex];
    postStepAnimationPending = unitLink->presentationCount - 1 >= visualState->stepIndex ? 0 : (postStepAnimationPending = 0, 1);
    animationId = stepCursor->presentationAnimationId;
    step = stepCursor;
    switch (animationId < 0xff) { case 0: postStepAnimationPending = 0; }
    if (unitLink->reflectionRequested) {
        BattleVisual_CreateTrackedUnitEffect(visualState, unit);
        lastPhaseIndex = 1;
        phaseOrder[0] = 1;
        phaseIndex = 0;
        goto kcond;
    }
    {
        s32 motionPhaseFirst = BattleVisual_ShouldPresentMotionPhaseFirst(stepCursor, 1);
        phaseIndex = 0;
        lastPhaseIndex = 1;
        if (motionPhaseFirst != 0 && motionPhaseFirst == 1) {
            phaseOrder[0] = 1;
            phaseOrder[1] = phaseIndex;
        } else {
            phaseOrder[0] = 0;
            phaseOrder[1] = 1;
        }
    }
    goto kcond;
kbody:
    switch (phaseOrder[phaseIndex]) {
    case 0:
        entryIndex = 0;
        goto c0;
    b0:
        if (!((visualState->stateFlags << 23) >> 31)) BattleVisual_QueueUnitValueIndicators(unit, stepCursor, visualState->actionContext->actingUnit);
        if (BattleVisual_ApplyUnitVisualStateRecord(visualState->battleContext, unit, visualState->actionContext->actingUnit, stepCursor, 0, &stateChangeFlags, visualState->effectHandle, animationId) != 0) animationId = 0xff;
        if (stepCursor->presentationFlags & 0x4000) {
            if (usedFallbackLink == 0 || Ability_HasSelfEffectOperation0EWithZeroArgument(abilityId) != 0) {
                if (!((visualState->stateFlags << 22) >> 31)) {
                    if (!tst400(unit)) UnitActor_QueueFadeByUnit(unit, 0x10, 1);
                }
            }
        }
        if (stepCursor->presentationFlags & 0x2000) BattleVisual_QueueIndicatorAboveUnit(unit, 3);
        if (stepCursor->presentationFlags & 0x4002) {
            if (usedFallbackLink == 0) BattleVisual_StartItemEffectSequence(visualState, referenceUnitSlot, unitSlot, stepCursor);
            ret = 0x12;
        } else if (stepCursor->presentationFlags & 0x80) {
            ItemEffectSoundsAccess *itemEffectEntry = BattleVisual_FindItemEffectResourceEntry(visualState->itemId, visualState->preparedResources + 0xc);
            if (itemEffectEntry != 0 && visualDefinition->hasItemEffect) Sound_PlayBattleEffect(itemEffectEntry->alternateSoundId);
            ret = 0x20;
        } else if (stepCursor->presentationFlags & 4) {
            ret = 0x50;
        }
        entryIndex++;
        stepCursor++;
    c0:
        if (entryIndex < 1) goto b0;
        UnitActor_SyncTextureUploadSuppressionToPaletteModeByUnit(unit);
        if (stateChangeFlags.paletteDesaturationUpdateRequested != 0) UnitActor_QueuePaletteOverrideUpdateByUnit(unit);
        if (stateChangeFlags.shrinkingAnimationSwitchRequested != 0) UnitActor_QueueSoundEffectByUnit(unit, 0x4f, 0x18);
        break;
    case 1:
        if (step->presentationFlags & 0x400) {
            if (unitLink->steps[4].values[0].valueMagnitude <= 0) {
                UnitActor_QueueDisplacementByUnit(unit, *(s8 *)&unitLink->steps[4].resultTileX, *(s8 *)&unitLink->steps[4].resultTileY, unitLink->steps[4].values[0].valueMagnitude);
            } else {
                u32 *displacementVisualArguments = Mem_AllocHeap5Tail(0xc);
                displacementVisualArguments[0] = (u32)visualState;
                displacementVisualArguments[1] = (u32)&unitLink->steps[4];
                displacementVisualArguments[2] = (u32)unitLink;
                UnitActor_QueueDisplacementCallbackByUnit(unit, *(s8 *)&unitLink->steps[4].resultTileX, *(s8 *)&unitLink->steps[4].resultTileY, BattleVisual_ApplyDisplacementStepVisuals, displacementVisualArguments);
                postStepAnimationPending = 0;
            }
        } else {
            BattleVisual_QueueUnitActionAnimation(visualState->actionContext->actingUnit, unit, unitLink->positionOverrideOriginalUnit, unitLink->facingDirection, animationId, usedFallbackLink, 0);
            switch (animationId < 0xff) { default: if (usedFallbackLink != 0) visualState->stateFlags |= 0x10; case 0: break; }
        }
        break;
    }
    phaseIndex++;
kcond:
    if (phaseIndex <= lastPhaseIndex) goto kbody;
    {
        u32 stepsExhausted;
        stepsExhausted = 0;
        if (stepCursor >= &unitLink->steps[unitLink->presentationCount]) stepsExhausted = 1;
        if (unitLink->positionOverrideOriginalUnit != 0) {
            if (stepsExhausted || unitLink->reflectionRequested) {
                UnitActor_QueueAnimationWaitByUnit(unit);
                BattleVisual_QueueActorRenderCopyTransition(visualState, visualState->actionContext->actingUnit, unitLink->positionOverrideOriginalUnit, unit, 0, visualState->actionContext->facingDirection);
            }
        }
    }
    if (postStepAnimationPending != 0) {
        switch (unitLink->stateAnimationId < 0xff) {
        default:
            UnitActor_QueueAnimationWaitByUnit(unit);
            UnitActor_QueueAnimationByUnit(unit, unitLink->stateAnimationId, 0xff, 2, 1);
            break;
        case 0:
            UnitActor_QueueAnimationWaitByUnit(unit);
        }
    }
    visualState->processedUnitStepCount = visualState->processedUnitStepCount + 1;
after:
    if (abilityId < 0x289 || abilityId > 0x289 + 0xc) ret = -1;
tail:
    if (nextUnitSlot != 0) {
        u32 nextUnit = Battle_GetUnitBySlotIndex(nextUnitSlot);
        BattleUnitResult *nextLink = BattleVisual_FindUnitLink(visualState->actionContext, nextUnit, startIndex + 1);
        if (nextLink == 0) return -1;
        if (BattleVisual_HasScaleChangeSteps(nextLink) == 0) {
            switch (nextLink->steps[0].presentationAnimationId < 0xff) { default: UnitActor_QueueAnimationPreloadByUnit(nextUnit, nextLink->steps[0].presentationAnimationId); case 0: break; }
        }
        if ((visualState->stateFlags << 24) >> 31) {
            if (nextLink->positionOverrideOriginalUnit != 0) {
                BattleActionResult *actionContext = visualState->actionContext;
                BattleVisual_QueueActorRenderCopyTransition(visualState, actionContext->actingUnit, nextLink->positionOverrideOriginalUnit, nextUnit, 1, actionContext->facingDirection);
            }
            if (BattleVisual_HasCommonTargetEffectRequests(nextLink) != 0) EfxCommon_CreateSingleTargetInstance(Unit_GetProperty(nextLink->unit, 2) & 0xff);
            if (visualState->stepIndex == 0) {
                if (nextLink->deferredGroupStart) {
                    UnitActor_GetEffectAttachmentPosition(visualState->actionContext->actingUnit, attachmentPosition);
                    Battle_StartFourPointCameraMove(attachmentPosition[0] - 0x80, attachmentPosition[1] - 0x78, 0x10);
                }
            }
        }
    }
    return ret;
}

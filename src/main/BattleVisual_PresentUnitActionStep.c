#include "types.h"

typedef struct { u8 pad[4]; u16 h4; u8 pad6[4]; u16 animationId; u8 pad2[0x2c]; } UnitVisualStepAccess;
typedef struct {
    u8 pad[0x10]; u32 unit; u32 renderSourceUnit; u16 postStepAnimationId; u8 stepCount : 4; u8 b1a_4 : 1; u8 b1a_r : 3; u8 animationFacing : 4; u8 b1b_4 : 2; u8 b1b_6 : 1; u8 b1b_7 : 1;
    u8 pad2[0x44];
    UnitVisualStepAccess steps[1];
} UnitVisualLinkAccess;
typedef struct {
    u8 pad[0x2c]; u16 h2c; u8 pad2[6]; u8 animationDirection; u8 pad3[3]; u32 unit;
} UnitStepActionAccess;
typedef struct {
    u8 pad[8]; u8 *preparedResources; UnitStepActionAccess *actionContext; u32 f10; u32 battleContext; u32 f18; u8 pad2[4]; u16 itemId; s8 stepIndex; s8 processedUnitStepCount; s16 unitStepAttemptCount; u8 pad3[2]; u32 f28;
} UnitActionStepStateAccess;
typedef struct { u8 pad[0x16]; u8 pad16a : 4; u8 f16_4 : 1; } ItemEffectGateAccess;
typedef struct { u8 pad[8]; u16 soundId; u16 alternateSoundId; } ItemEffectSoundsAccess;

extern u32 Battle_GetUnitBySlotIndex(u32 unitSlotIndex);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern UnitVisualLinkAccess *BattleVisual_FindUnitLink(UnitStepActionAccess *actionContext, u32 unit, s32 startIndex);
extern UnitVisualLinkAccess *Battle_GetFallbackActionUnitList(UnitStepActionAccess *actionContext);
extern u32 BattleVisual_GetEffectiveAbilityId(UnitStepActionAccess *actionContext);
extern ItemEffectGateAccess *SystemData_GetAbilityVisualEntry(u32 abilityId);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern void BattleVisual_CreateTrackedUnitEffect(UnitActionStepStateAccess *visualState, u32 unit);
extern s32 BattleVisual_ShouldPresentMotionPhaseFirst(void *steps, s32 stepCount);
extern void BattleVisual_QueueUnitValueIndicators(u32 unit, void *step, u32 referenceUnit);
extern s32 BattleVisual_ApplyUnitVisualStateRecord(u32 battleContext, u32 unit, u32 referenceUnit, void *step, u32 e, void *stateChangeFlagsOut, u32 g, u32 animationId);
extern s32 Ability_HasSelfEffectOperation0EWithZeroArgument(u32 v);
extern void UnitActor_QueueFadeByUnit(u32 unit, u32 stepCount, u32 fadeOut);
extern void BattleVisual_QueueIndicatorAboveUnit(u32 unit, u32 indicatorKind);
extern void BattleVisual_StartItemEffectSequence(UnitActionStepStateAccess *visualState, u32 referenceUnitSlot, u32 unitSlot, void *step);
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
extern void BattleVisual_QueueActorRenderCopyTransition(UnitActionStepStateAccess *visualState, u32 referenceUnit, u32 referenceActorUnit, u32 copiedActorUnit, u32 d, u32 direction);
extern void UnitActor_QueueAnimationByUnit(u32 unit, u32 animationId, u32 facing, u32 animationFlags, u32 forceCacheCleanup);
extern s32 BattleVisual_HasScaleChangeSteps(UnitVisualLinkAccess *unitLink);
extern void UnitActor_QueueAnimationPreloadByUnit(u32 unit, s32 animationId);
extern s32 BattleVisual_HasCommonTargetEffectRequests(UnitVisualLinkAccess *unitLink);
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
    s16 xy[4];
    s32 phaseIndex;
    s32 lastPhaseIndex;
    ItemEffectGateAccess *visualDefinition;
    u32 referenceUnitSlot;
    u8 unitSlot;
    UnitVisualLinkAccess *unitLink;
    UnitVisualStepAccess *step;
    s32 postStepAnimationPending;
    s32 ret = -1;
    s32 entryIndex;
    u32 unit;
    u32 usedFallbackLink;
    UnitVisualStepAccess *stepCursor;
    u32 animationId;
    u32 abilityId;

    if (unitSlotIndex == 0) goto tail;
    unit = Battle_GetUnitBySlotIndex(unitSlotIndex);
    MI_CpuFill8(&stateChangeFlags, 0, 8);
    visualState->unitStepAttemptCount = visualState->unitStepAttemptCount + 1;
    unitLink = BattleVisual_FindUnitLink(visualState->actionContext, unit, startIndex);
    usedFallbackLink = 0;
    if (unitLink == 0) {
        if (!(visualState->actionContext->h2c & 8)) return -1;
        unitLink = Battle_GetFallbackActionUnitList(visualState->actionContext);
        usedFallbackLink = 1;
    }
    abilityId = BattleVisual_GetEffectiveAbilityId(visualState->actionContext);
    if (visualState->actionContext->unit == unitLink->unit) visualState->f28 |= 0x10;
    if (!(unitLink->stepCount > visualState->stepIndex)) goto after;
    visualDefinition = SystemData_GetAbilityVisualEntry(abilityId);
    if (visualState->actionContext->unit != 0) referenceUnitSlot = Unit_GetProperty(visualState->actionContext->unit, 2) & 0xff;
    unitSlot = Unit_GetProperty(unit, 2);
    stepCursor = &unitLink->steps[visualState->stepIndex];
    postStepAnimationPending = unitLink->stepCount - 1 >= visualState->stepIndex ? 0 : (postStepAnimationPending = 0, 1);
    animationId = stepCursor->animationId;
    step = stepCursor;
    switch (animationId < 0xff) { case 0: postStepAnimationPending = 0; }
    if (unitLink->b1b_6) {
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
        if (!((visualState->f28 << 23) >> 31)) BattleVisual_QueueUnitValueIndicators(unit, stepCursor, visualState->actionContext->unit);
        if (BattleVisual_ApplyUnitVisualStateRecord(visualState->battleContext, unit, visualState->actionContext->unit, stepCursor, 0, &stateChangeFlags, visualState->f18, animationId) != 0) animationId = 0xff;
        if (stepCursor->h4 & 0x4000) {
            if (usedFallbackLink == 0 || Ability_HasSelfEffectOperation0EWithZeroArgument(abilityId) != 0) {
                if (!((visualState->f28 << 22) >> 31)) {
                    if (!tst400(unit)) UnitActor_QueueFadeByUnit(unit, 0x10, 1);
                }
            }
        }
        if (stepCursor->h4 & 0x2000) BattleVisual_QueueIndicatorAboveUnit(unit, 3);
        if (stepCursor->h4 & 0x4002) {
            if (usedFallbackLink == 0) BattleVisual_StartItemEffectSequence(visualState, referenceUnitSlot, unitSlot, stepCursor);
            ret = 0x12;
        } else if (stepCursor->h4 & 0x80) {
            ItemEffectSoundsAccess *itemEffectEntry = BattleVisual_FindItemEffectResourceEntry(visualState->itemId, visualState->preparedResources + 0xc);
            if (itemEffectEntry != 0 && visualDefinition->f16_4) Sound_PlayBattleEffect(itemEffectEntry->alternateSoundId);
            ret = 0x20;
        } else if (stepCursor->h4 & 4) {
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
        if (step->h4 & 0x400) {
            if (*(s16 *)((u8 *)unitLink + 0x100 + 0x4e) <= 0) {
                UnitActor_QueueDisplacementByUnit(unit, *(s8 *)((u8 *)unitLink + 0x100 + 0x74), *(s8 *)((u8 *)unitLink + 0x100 + 0x75), *(s16 *)((u8 *)unitLink + 0x100 + 0x4e));
            } else {
                u32 *displacementVisualArguments = Mem_AllocHeap5Tail(0xc);
                displacementVisualArguments[0] = (u32)visualState;
                displacementVisualArguments[1] = (u32)((u8 *)unitLink + 0x140);
                displacementVisualArguments[2] = (u32)unitLink;
                UnitActor_QueueDisplacementCallbackByUnit(unit, *(s8 *)((u8 *)unitLink + 0x100 + 0x74), *(s8 *)((u8 *)unitLink + 0x100 + 0x75), BattleVisual_ApplyDisplacementStepVisuals, displacementVisualArguments);
                postStepAnimationPending = 0;
            }
        } else {
            BattleVisual_QueueUnitActionAnimation(visualState->actionContext->unit, unit, unitLink->renderSourceUnit, unitLink->animationFacing, animationId, usedFallbackLink, 0);
            switch (animationId < 0xff) { default: if (usedFallbackLink != 0) visualState->f28 |= 0x10; case 0: break; }
        }
        break;
    }
    phaseIndex++;
kcond:
    if (phaseIndex <= lastPhaseIndex) goto kbody;
    {
        u32 stepsExhausted;
        stepsExhausted = 0;
        if (stepCursor >= &unitLink->steps[unitLink->stepCount]) stepsExhausted = 1;
        if (unitLink->renderSourceUnit != 0) {
            if (stepsExhausted || unitLink->b1b_6) {
                UnitActor_QueueAnimationWaitByUnit(unit);
                BattleVisual_QueueActorRenderCopyTransition(visualState, visualState->actionContext->unit, unitLink->renderSourceUnit, unit, 0, visualState->actionContext->animationDirection);
            }
        }
    }
    if (postStepAnimationPending != 0) {
        switch (unitLink->postStepAnimationId < 0xff) {
        default:
            UnitActor_QueueAnimationWaitByUnit(unit);
            UnitActor_QueueAnimationByUnit(unit, unitLink->postStepAnimationId, 0xff, 2, 1);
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
        UnitVisualLinkAccess *nextLink = BattleVisual_FindUnitLink(visualState->actionContext, nextUnit, startIndex + 1);
        if (nextLink == 0) return -1;
        if (BattleVisual_HasScaleChangeSteps(nextLink) == 0) {
            switch (nextLink->steps[0].animationId < 0xff) { default: UnitActor_QueueAnimationPreloadByUnit(nextUnit, nextLink->steps[0].animationId); case 0: break; }
        }
        if ((visualState->f28 << 24) >> 31) {
            if (nextLink->renderSourceUnit != 0) {
                UnitStepActionAccess *actionContext = visualState->actionContext;
                BattleVisual_QueueActorRenderCopyTransition(visualState, actionContext->unit, nextLink->renderSourceUnit, nextUnit, 1, actionContext->animationDirection);
            }
            if (BattleVisual_HasCommonTargetEffectRequests(nextLink) != 0) EfxCommon_CreateSingleTargetInstance(Unit_GetProperty(nextLink->unit, 2) & 0xff);
            if (visualState->stepIndex == 0) {
                if (nextLink->b1a_4) {
                    UnitActor_GetEffectAttachmentPosition(visualState->actionContext->unit, xy);
                    Battle_StartFourPointCameraMove(xy[0] - 0x80, xy[1] - 0x78, 0x10);
                }
            }
        }
    }
    return ret;
}

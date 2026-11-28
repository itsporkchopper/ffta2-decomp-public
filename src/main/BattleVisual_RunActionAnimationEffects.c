#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

typedef struct { u32 f0, f4, f8; void (*yield)(u32); } TaskYieldAccess;
typedef struct { u8 pad[0xc90c]; TaskYieldAccess *task; } ActionPresentationContextAccess;
typedef struct { u8 pad[0x10]; u8 targetTileX, targetTileY; u16 p12 : 3; u16 scriptVariantIndex : 5; u16 r12 : 8; u8 pad14[0xc]; u32 animationAbilityId; u8 pad24[8]; u16 presentationControlFlags; u16 itemId; u8 pad30[4]; u8 animationDirection, presentationMode; u16 overrideAbilityId; u32 unit; } ActionInputAccess;
typedef struct {
    u8 pad0[3]; u8 effectStartCue; u16 weaponAnimationOperation; u8 primaryStageCue, primaryStageDelay, secondaryPauseCue, secondaryPauseDelay, tertiaryPauseCue, tertiaryPauseDelay; u8 pad_c[10];
    u8 p16_0 : 1; u8 p16_1 : 1; u8 p16_2 : 1; u8 p16_3 : 1; u8 p16_4 : 1; u8 cueItemEffectSequenceSuppressed : 1; u8 p16_6 : 1; u8 p16_7 : 1;
} ActionVisualDefinitionAccess;
typedef struct { u8 pad[2]; u16 itemSoundGateValue; } ActionSoundGateAccess;
typedef struct { u32 effectHandle; u16 animationId; u16 tileHeightDifferenceClass; u32 scriptVm; u32 itemEffectCount; } ActionVisualResourcesAccess;
typedef struct { u8 pad[8]; u32 userData; } TaskUserDataAccess;
typedef struct {
    u32 f0, f4, f8, fc, unit, renderSourceUnit;
    u8 pad[3];
    u8 p1b_0 : 1; u8 p1b_1 : 1; u8 p1b_2 : 1; u8 p1b_3 : 1; u8 p1b_4 : 1; u8 p1b_5 : 1; u8 p1b_6 : 1; u8 p1b_7 : 1;
} Nd;
typedef struct {
    u32 arrowCurveStartDelayed : 1; u32 itemAnimationModeEnabled : 1; u32 curveTaskPending : 1; u32 alternateArrowPhaseHandled : 1; u32 cueHandledFlagsForced : 1; u32 animationCompletionReportRequested : 1; u32 animationCompletionReported : 1; u32 nextUnitPreparationEnabled : 1;
} ActionVisualFlagsAccess;
typedef struct {
    u32 renderCopies, trackedEffects;
    ActionVisualResourcesAccess *resources; ActionInputAccess *actionContext; u32 arrowCurveData; ActionPresentationContextAccess *battleContext; u32 f18; u32 pendingEffectHandle;
    u16 itemId; u8 stepIndex; u8 processedUnitStepCount; s16 unitStepAttemptCount; u8 p26[2];
    ActionVisualFlagsAccess presentationFlags; u8 pad2c[0];
} UnitActionStepStateAccess;
typedef struct { UnitActionStepStateAccess *unitStepState; u8 *unitSlots; s32 unitCount; u32 task; } UnitActionStepsAccess;
typedef struct {
    u16 effectStartHandled : 1; u16 primaryStageHandled : 1; u16 secondaryPauseHandled : 1; u16 tertiaryPauseHandled : 1; u16 unitStepCueNineHandled : 1; u16 unitStepCueThreeHandled : 1; u16 itemEffectWaitCueHandled : 1; u16 itemCueZeroHandled : 1;
    u16 itemCueTwoHandled : 1; u16 tileFrameCueFourteenHandled : 1; u16 tileFrameCueThirteenHandled : 1; u16 soundCueSixteenHandled : 1; u16 cueFlagsRefreshPending : 1;
} ActionCueFlagsAccess;
typedef struct {
    u32 actionContext, scriptTask; u32 parentTask; ActionInputAccess *scriptActionContext; u8 b10; u8 p11; struct { u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 effectRequestSubmitted : 1; u8 b5 : 1; u8 actionAnimationHandled : 1; u8 b7 : 1; } scriptControlFlags; u8 p13[0x101];
    u32 effectHandle; u8 p118[2]; ActionCueFlagsAccess animationCueControlFlags; u32 itemEffectTable; u8 p120[0xfc]; u32 preparedResources; UnitActionStepStateAccess *unitStepState; u32 scriptTaskPending;
} ActionScriptStateAccess;
typedef struct { u8 unitSlot; u8 p[3]; u8 *unitSlots; s32 unitCount; u32 effectHandle; void *unitStepCallbackA; UnitActionStepStateAccess *callbackContextA; void *unitStepCallbackB; UnitActionStepStateAccess *callbackContextB; u8 cameraFocusTileX, cameraFocusTileY; u8 p2[2]; u32 instanceFlags; u32 flaggedActionUnitMask; u8 pad[4]; } ActionEffectRequestAccess;

extern u32 AbilityEntry_GetData(u32 a);
extern void EfxElement_SetSceneOffsetScale(u32 scaleFx12);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern u32 BattleVisual_GetEffectiveAbilityId(ActionInputAccess *w);
extern void BattleVisual_CreateActorRenderCopies(UnitActionStepStateAccess *q, ActionInputAccess *w);
extern void EfxElement_SetOamSpriteDrawingSuppressed(u32 a);
extern void BattleEffect_SetActorPaletteTransfersSuppressed(u32 a);
extern void *Task_Create(u32 a, void *f, u32 b, u32 c);
extern void Task_Pause(TaskYieldAccess *v);
extern ActionVisualDefinitionAccess *SystemData_GetAbilityVisualEntry(u32 a);
extern s32 Unit_IsType85(u32 a);
extern void EfxPool_ApplyDirectionFlags(u32 *out, u32 a);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern Nd *Battle_GetPrimaryActionUnitList(ActionInputAccess *w);
extern Nd *Battle_GetNextActionUnitEntry(ActionInputAccess *w, Nd *n);
extern void BattleVisual_PresentUnitActionStep(UnitActionStepStateAccess *q, u32 b, u32 c, u32 d);
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *a, u32 b);
extern u32 UnitActor_FindByUnit(u8 *a, u32 b);
extern void UnitActor_SetAnimationLayerVisible(u32 actor, u32 animationId, u32 layerIndex, u32 visible);
extern void UnitActor_QueueAnimationByUnit(u32 a, u32 b, u32 c, u32 d, u32 e);
extern s32 ItemData_IsTypeNineteenOrTwenty(u32 a);
extern s32 ItemData_IsTypeFifteenOrSixteen(u32 a);
extern s32 ItemData_IsTypeSeventeen(u32 a);
extern s32 ItemData_IsNoneOrTypeFourteen(u32 a);
extern s32 Battle_UsesTypeTwentyFourItemArrowCurve(u32 a, u32 b);
extern void Sound_PlayBattleEffect(u32 a);
extern void UnitActor_SetAnimationPaused(u32 actor, u32 paused);
extern u32 BattleVisual_BuildFlaggedActionUnitMask(ActionInputAccess *actionContext);
extern void EfxPool_CreateInstance(ActionEffectRequestAccess *request);
extern u32 UnitActor_CollectFirstLayerAnimationEvents(u8 *buf, u32 actor);
extern s32 Array_ContainsS16(u8 *buf, u32 valueCount, u32 searchValue);
extern Nd *BattleVisual_FindItemEffectResourceEntry(u32 a, u32 *b);
extern u32 ItemData_GetRecord(u32 a);
extern u32 BattleVisual_SelectItemEffectSequenceIndex(u32 tileHeightDifferenceClass);
extern void EfxPool_StartMappedSequenceWithInitialData(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
extern s32 BattleVisual_FirstUnitResultHasMultiplePresentationSteps(ActionInputAccess *w);
extern s32 BattleVisual_IsItemEffectSequenceWaitComplete(u32 *a);
extern s32 UnitActor_IsBelowFlaggedTileSurfaceByUnit(u32 a);
extern void Unit_GetTilePosition(u32 a, u8 *b, u8 *c);
extern s32 Unit_GetFootprintAndRenderVariant(u32 a);
extern void UnitActorManager_QueueFrameSequenceAtTile(u8 *s, u32 a, u32 b, u32 c, u32 d);
extern s32 UnitActor_IsAnimationFinished(u32 a);
extern s32 UnitActor_IsAnimationPaused(u32 a);
extern void UnitActor_UpdateItemVisual(u32 a, u32 b, u32 c, u32 d);
extern void Efx_WaitForHandleFinishedOrAbsent(u32 effectHandle, TaskYieldAccess *task);
extern s32 UnitActor_AreAllQueuesEmpty(u8 *a);
extern s32 Efx_IsHandleSequenceActive(u32 a, u32 b);
extern void Efx_RequestHandleRelease(u32 a);
extern void UnitActor_QueueAllAnimationWaits(u8 *a);
extern void BattleVisual_ClearActorRenderCopies(UnitActionStepStateAccess *q);
extern s32 BattleVisual_AreTrackedUnitEffectsFinishedOrAbsent(UnitActionStepStateAccess *q);
extern void BattleVisual_ClearTrackedUnitEffects(UnitActionStepStateAccess *q);
extern void BattleScript_DispatchActionVisualNative(void);
extern void BattleVisual_RunActionScriptTask(void);
extern void BattleVisual_RunArrowCurveTask(void);
extern void BattleVisual_RunUnitArrowCurveTask(void);
extern void BattleVisual_RunUnitActionStepsTask(void);
extern struct { u8 b0, b1; u8 b2 : 1; } gEfxScenePaletteTransitionControlStorage;

static inline s32 ltff(ActionVisualResourcesAccess *a) { return (s32)(a->animationId < 0xff); }
#define YIELD(n) (battleContext->task->yield(n))
#define OTHER ((u8 *)battleContext + 0x1b8 + 0x9c00)
#define WAITLOOP(x, LB, LC) goto LC; LB: YIELD(1); LC: if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, (x)) == 0) goto LB

#define UNPACK(yy) \
    itemCueZeroHandled = (u8)(yy).animationCueControlFlags.itemCueZeroHandled; effectStartHandled = (u8)(yy).animationCueControlFlags.effectStartHandled; primaryStageHandled = (u8)(yy).animationCueControlFlags.primaryStageHandled; secondaryPauseHandled = (u8)(yy).animationCueControlFlags.secondaryPauseHandled; \
    tertiaryPauseHandled = (u8)(yy).animationCueControlFlags.tertiaryPauseHandled; unitStepCueNineHandled = (u8)(yy).animationCueControlFlags.unitStepCueNineHandled; unitStepCueThreeHandled = (u8)(yy).animationCueControlFlags.unitStepCueThreeHandled; itemEffectWaitCueHandled = (u8)(yy).animationCueControlFlags.itemEffectWaitCueHandled; \
    tileFrameCueFourteenHandled = (u8)(yy).animationCueControlFlags.tileFrameCueFourteenHandled; tileFrameCueThirteenHandled = (u8)(yy).animationCueControlFlags.tileFrameCueThirteenHandled; soundCueSixteenHandled = (u8)(yy).animationCueControlFlags.soundCueSixteenHandled; itemCueTwoHandled = (u8)(yy).animationCueControlFlags.itemCueTwoHandled

#define BLOCKX(N) \
    if (actionContext->unit != 0 && ltff(resources)) { \
        if (actionContext->presentationMode == 1) { \
            UnitActor_SetAnimationLayerVisible(actingUnitActor, resources->animationId, 1, 1); \
            UnitActor_SetAnimationLayerVisible(actingUnitActor, resources->animationId, 2, 0); \
        } \
        if (actionContext->presentationMode != 7 && actionContext->presentationMode != 8) { \
            if (actionContext->scriptVariantIndex == 0 || actionContext->scriptVariantIndex > 4) { \
                WAITLOOP(actionContext->unit, wa##N, wb##N); \
                UnitActor_QueueAnimationByUnit(actionContext->unit, resources->animationId, actionContext->animationDirection, (u8)(((unitStepState.presentationFlags.itemAnimationModeEnabled && unitStepState.itemId != 0) ? 0x40 : 0) | 2), 0); \
                if (actionContext->scriptVariantIndex == 0 && unitStepState.presentationFlags.itemAnimationModeEnabled && ItemData_IsTypeNineteenOrTwenty(unitStepState.itemId) != 0 && soundGateRecord->itemSoundGateValue != 0xfffb) Sound_PlayBattleEffect(0x4c); \
                WAITLOOP(actionContext->unit, wc##N, wd##N); \
                UnitActor_SetAnimationPaused(actingUnitActor, 0); \
            } \
        } \
        scriptState.scriptControlFlags.actionAnimationHandled = 1; \
    }

#define EBLOCK(ee) \
    MI_CpuFill8(&(ee), 0, 0x30); \
    (ee).unitSlots = unitSlots; \
    (ee).unitSlot = effectUnitSlot; \
    (ee).unitCount = unitCount; \
    (ee).effectHandle = resources->effectHandle; \
    (ee).unitStepCallbackA = BattleVisual_PresentUnitActionStep; \
    (ee).callbackContextA = &unitStepState; \
    (ee).unitStepCallbackB = BattleVisual_PresentUnitActionStep; \
    (ee).callbackContextB = &unitStepState; \
    (ee).cameraFocusTileX = actionContext->targetTileX; \
    (ee).cameraFocusTileY = actionContext->targetTileY; \
    (ee).instanceFlags = instanceRequestFlags; \
    (ee).flaggedActionUnitMask = BattleVisual_BuildFlaggedActionUnitMask(actionContext); \
    EfxPool_CreateInstance(&(ee)); \
    scriptState.scriptControlFlags.effectRequestSubmitted = 1

void BattleVisual_RunActionAnimationEffects(ActionPresentationContextAccess *battleContext, ActionInputAccess *actionContext, ActionVisualResourcesAccess *resources)
{
    ActionSoundGateAccess *soundGateRecord;
    u32 abilityId;
    u8 actionUnitSlot;
    u8 effectUnitSlot;
    s32 unitCount;
    u8 effectStartHandled;
    u8 primaryStageHandled;
    u8 secondaryPauseHandled;
    u8 tertiaryPauseHandled;
    u8 unitStepCueNineHandled;
    u8 unitStepCueThreeHandled;
    u8 itemEffectWaitCueHandled;
    u8 itemCueZeroHandled;
    u8 itemCueTwoHandled;
    u8 tileFrameCueFourteenHandled;
    u8 tileFrameCueThirteenHandled;
    u8 soundCueSixteenHandled;
    u8 soundCueFifteenHandled;
    u32 soundCueTwentyTwoHandled;
    u32 soundCueCount;
    u8 hasActionAnimationId;
    u32 pendingCurveTask;
    u32 processUnitSteps;
    u32 itemSoundHandled;
    u32 itemEffectTextureXFlip;
    ActionScriptStateAccess scriptState;
    UnitActionStepStateAccess unitStepState;
    UnitActionStepsAccess unitSteps;
    u8 unitSlots[0x14];
    u8 animationEventBuffer[0x20];
    ActionEffectRequestAccess initialEffectRequest;
    ActionEffectRequestAccess cueEffectRequest;
    ActionEffectRequestAccess finalEffectRequest;
    u32 instanceRequestFlags;
    u8 tilePositionPairs[4];
    ActionVisualDefinitionAccess *visualDefinition;
    Nd *unitLinkCursor, *primaryUnitLink;
    u32 actingUnitActor, animationEventCount, r10;
    Nd *itemEffectEntry;

    unitStepState.f18 = resources->effectHandle;
    soundGateRecord = (ActionSoundGateAccess *)AbilityEntry_GetData(actionContext->animationAbilityId & 0xffff);
    EfxElement_SetSceneOffsetScale(0x1000);
    MI_CpuFill8(&unitStepState, 0, 0x2c);
    MI_CpuFill8(&scriptState, 0, 0x228);
    MI_CpuFill8(&unitSteps, 0, 0x10);
    ((u32 *)&scriptState)[2] = *(u32 *)((u8 *)battleContext + 0xc90c);
    scriptState.scriptTaskPending = 0;
    scriptState.unitStepState = &unitStepState;
    unitStepState.itemId = actionContext->itemId;
    unitStepState.stepIndex = 0;
    unitSteps.unitStepState = &unitStepState;
    unitStepState.resources = resources;
    unitStepState.actionContext = actionContext;
    unitStepState.battleContext = battleContext;
    abilityId = BattleVisual_GetEffectiveAbilityId(actionContext);
    if (actionContext->presentationControlFlags & 0x10) abilityId = actionContext->overrideAbilityId;
    BattleVisual_CreateActorRenderCopies(&unitStepState, actionContext);
    if (actionContext->presentationControlFlags & 0x20) {
        EfxElement_SetOamSpriteDrawingSuppressed(1);
        BattleEffect_SetActorPaletteTransfersSuppressed(1);
    }
    if (resources->scriptVm != 0) {
        TaskUserDataAccess *scriptTask;
        scriptState.itemEffectTable = (u32)&resources->itemEffectCount;
        scriptState.effectHandle = resources->effectHandle;
        scriptState.b10 = 0;
        scriptState.scriptTaskPending = 1;
        scriptState.scriptActionContext = actionContext;
        scriptState.preparedResources = (u32)resources;
        scriptState.actionContext = (u32)actionContext;
        *(void **)((u8 *)resources->scriptVm + 0x21c) = (void *)BattleScript_DispatchActionVisualNative;
        scriptTask = Task_Create(5, BattleVisual_RunActionScriptTask, 0x1400, 0xa9);
        scriptTask->userData = (u32)&scriptState;
        scriptState.scriptTask = (u32)scriptTask;
        Task_Pause((TaskYieldAccess *)scriptState.parentTask);
        ((TaskYieldAccess *)scriptState.parentTask)->yield(1);
    }
    unitSteps.unitSlots = unitSlots;
    instanceRequestFlags = 0;
    visualDefinition = SystemData_GetAbilityVisualEntry(abilityId);
    if (visualDefinition->p16_3) instanceRequestFlags |= 1;
    if (Unit_IsType85(actionContext->unit) != 0) EfxPool_ApplyDirectionFlags(&instanceRequestFlags, 2);
    else EfxPool_ApplyDirectionFlags(&instanceRequestFlags, actionContext->animationDirection);
    if (visualDefinition->p16_6) instanceRequestFlags |= 8;
    effectUnitSlot = actionUnitSlot = 0;
    if (actionContext->unit != 0) {
        effectUnitSlot = actionUnitSlot = (u8)Unit_GetProperty(actionContext->unit, 2);
    }
    unitCount = 0;
    unitLinkCursor = Battle_GetPrimaryActionUnitList(actionContext);
    goto c1;
    b1:
    if (unitLinkCursor->unit != 0) {
        unitSlots[unitCount] = Unit_GetProperty(unitLinkCursor->unit, 2);
        if (effectUnitSlot == 0) effectUnitSlot = unitSlots[unitCount];
        unitCount++;
    }
    unitLinkCursor = Battle_GetNextActionUnitEntry(actionContext, unitLinkCursor);
    c1:
    if (unitLinkCursor != 0) goto b1;
    unitSteps.unitCount = unitCount;
    if ((unitCount) != 0) BattleVisual_PresentUnitActionStep(&unitStepState, 0, unitSlots[0], 0);
    unitStepState.presentationFlags.itemAnimationModeEnabled = 0;
    if (visualDefinition->weaponAnimationOperation == 0xffff || visualDefinition->weaponAnimationOperation == 0xfffd) unitStepState.presentationFlags.itemAnimationModeEnabled = 1;
    if (resources->effectHandle != 0) {
        r10 = 0;
        goto c2;
        b2:
        BattleVisual_PresentUnitActionStep(&unitStepState, 0, unitSlots[r10], 0);
        r10++;
        c2:
        if ((s32)r10 < unitCount && (s32)r10 < 5) goto b2;
    }
    pendingCurveTask = 0;
    UNPACK(scriptState);
    soundCueFifteenHandled = pendingCurveTask;
    hasActionAnimationId = resources->animationId < 0xff;
    soundCueCount = 0;
    soundCueTwentyTwoHandled = 0;
    unitStepState.presentationFlags.nextUnitPreparationEnabled = 1;
    if (unitCount != 0) {
        BattleVisual_PresentUnitActionStep(&unitStepState, soundCueCount, unitSlots[0], soundCueCount);
        primaryUnitLink = Battle_GetPrimaryActionUnitList(actionContext);
        if (primaryUnitLink != 0 && primaryUnitLink->renderSourceUnit != 0) {
            WAITLOOP(primaryUnitLink->unit, wl1, wl2);
        }
    }
    if (actionContext->unit == 0) actingUnitActor = 0;
    else actingUnitActor = UnitActor_FindByUnit(OTHER, actionContext->unit);
    switch (resources->animationId < 0xff) {
    default:
        if (visualDefinition->primaryStageCue == 0xfe && visualDefinition->primaryStageDelay != 0) break;
        BLOCKX(1)
        break;
    case 0:
        break;
    }
    if (visualDefinition->effectStartCue != 0xff && ltff(resources)) {
        if (primaryStageHandled == 0 && visualDefinition->primaryStageCue == 0xfe && visualDefinition->primaryStageDelay != 0) {
            primaryStageHandled = 1;
            YIELD(visualDefinition->primaryStageDelay);
            BLOCKX(2)
        }
    } else {
        effectStartHandled = 1;
        if (resources->effectHandle != 0) {
            EBLOCK(initialEffectRequest);
        }
        if (primaryStageHandled == 0 && visualDefinition->primaryStageCue == 0xfe && visualDefinition->primaryStageDelay != 0) {
            primaryStageHandled = 1;
            YIELD(visualDefinition->primaryStageDelay);
            BLOCKX(3)
        }
        if (primaryStageHandled == 0 && visualDefinition->primaryStageCue == 0xff && visualDefinition->primaryStageDelay != 0) {
            primaryStageHandled = 1;
            if (actingUnitActor) UnitActor_SetAnimationPaused(actingUnitActor, primaryStageHandled);
            YIELD(visualDefinition->primaryStageDelay);
            if (actingUnitActor) UnitActor_SetAnimationPaused(actingUnitActor, 0);
        }
    }
    if (actionContext->unit == 0) goto done;
    actingUnitActor = UnitActor_FindByUnit(OTHER, actionContext->unit);
    primaryUnitLink = Battle_GetPrimaryActionUnitList(actionContext);
    top:
    r10 = 0;
    processUnitSteps = 0;
    if (scriptState.animationCueControlFlags.cueFlagsRefreshPending) {
        UNPACK(scriptState);
        scriptState.animationCueControlFlags.cueFlagsRefreshPending = 0;
    }
    if (unitStepState.presentationFlags.cueHandledFlagsForced) {
        effectStartHandled = itemCueZeroHandled = 1;
        primaryStageHandled = itemCueZeroHandled; secondaryPauseHandled = itemCueZeroHandled; tertiaryPauseHandled = itemCueZeroHandled; unitStepCueNineHandled = itemCueZeroHandled; unitStepCueThreeHandled = itemCueZeroHandled; itemEffectWaitCueHandled = itemCueZeroHandled; tileFrameCueFourteenHandled = itemCueZeroHandled; tileFrameCueThirteenHandled = itemCueZeroHandled; soundCueSixteenHandled = itemCueZeroHandled; itemCueTwoHandled = itemCueZeroHandled; soundCueFifteenHandled = itemCueZeroHandled;
    }
    YIELD(1);
    if (actingUnitActor == 0) animationEventCount = 0;
    else animationEventCount = UnitActor_CollectFirstLayerAnimationEvents(animationEventBuffer, actingUnitActor);
    if (itemCueZeroHandled == 0 && Array_ContainsS16(animationEventBuffer, animationEventCount, 0) != 0) { r10 = 1; itemCueZeroHandled = 1; }
    if (itemCueTwoHandled == 0 && Array_ContainsS16(animationEventBuffer, animationEventCount, 2) != 0) { r10 = 1; itemCueTwoHandled = 1; }
    if (r10 != 0) {
        itemSoundHandled = 0;
        itemEffectEntry = BattleVisual_FindItemEffectResourceEntry(unitStepState.itemId, &resources->itemEffectCount);
        if (unitStepState.presentationFlags.itemAnimationModeEnabled) {
            if (ItemData_IsTypeFifteenOrSixteen(unitStepState.itemId) != 0) {
                Sound_PlayBattleEffect(0x4b);
                itemSoundHandled = 1;
            } else if (ItemData_IsTypeNineteenOrTwenty(unitStepState.itemId) != 0) {
                if (actionContext->scriptVariantIndex == 0) Sound_PlayBattleEffect(*(u8 *)(ItemData_GetRecord(unitStepState.itemId) + 0xd));
                itemSoundHandled = 1;
            }
        }
        if (itemEffectEntry != 0 && itemSoundHandled == 0) {
            if (unitStepState.presentationFlags.itemAnimationModeEnabled && ItemData_IsTypeSeventeen(unitStepState.itemId) != 0) {
                if (soundGateRecord->itemSoundGateValue != 0xfffb) Sound_PlayBattleEffect(0x4c);
            } else if (itemEffectEntry != 0) {
                if (ItemData_IsNoneOrTypeFourteen(unitStepState.itemId) == 0 && !visualDefinition->cueItemEffectSequenceSuppressed) {
                    itemEffectTextureXFlip = 0;
                    if (actionContext->presentationMode == 1 || visualDefinition->weaponAnimationOperation == 0xfffd) {
                        if (*(u16 *)ItemData_GetRecord(unitStepState.itemId) != 6 && itemCueTwoHandled == 0) itemEffectTextureXFlip = 1;
                    }
                    EfxPool_StartMappedSequenceWithInitialData(itemEffectEntry->f0, BattleVisual_SelectItemEffectSequenceIndex((u8)resources->tileHeightDifferenceClass), actionUnitSlot, 0, 0, itemEffectTextureXFlip);
                }
                if (Battle_UsesTypeTwentyFourItemArrowCurve(unitStepState.itemId, abilityId) != 0 && itemEffectEntry != 0 && actionContext->scriptVariantIndex == 0) Sound_PlayBattleEffect(*(u16 *)((u8 *)itemEffectEntry + 8));
            }
        }
        if (primaryUnitLink == 0 || !primaryUnitLink->p1b_4) Battle_UsesTypeTwentyFourItemArrowCurve(unitStepState.itemId, abilityId);
        itemCueZeroHandled = 1;
    }
    if (effectStartHandled == 0 && Array_ContainsS16(animationEventBuffer, animationEventCount, visualDefinition->effectStartCue) != 0) {
        effectStartHandled = 1;
        if (resources->effectHandle != 0) {
            EBLOCK(cueEffectRequest);
        }
        if (primaryStageHandled == 0 && visualDefinition->primaryStageCue == 0xfe && visualDefinition->primaryStageDelay != 0) {
            primaryStageHandled = 1;
            YIELD(visualDefinition->primaryStageDelay);
            BLOCKX(4)
        }
        if (primaryStageHandled == 0 && visualDefinition->primaryStageCue == 0xff && visualDefinition->primaryStageDelay != 0) {
            if (actingUnitActor) UnitActor_SetAnimationPaused(actingUnitActor, 1);
            YIELD(visualDefinition->primaryStageDelay);
            if (actingUnitActor) UnitActor_SetAnimationPaused(actingUnitActor, 0);
        }
    }
    if (soundCueFifteenHandled == 0 && Array_ContainsS16(animationEventBuffer, animationEventCount, 0xf) != 0) {
        Sound_PlayBattleEffect(0x17);
        soundCueFifteenHandled = 1;
    }
    if (soundCueTwentyTwoHandled == 0 && Array_ContainsS16(animationEventBuffer, animationEventCount, 0x16) != 0) {
        soundCueTwentyTwoHandled = 1;
        Sound_PlayBattleEffect(0x5a);
    }
    if (Array_ContainsS16(animationEventBuffer, animationEventCount, 0x15) != 0) {
        switch (soundCueCount) {
        case 0: Sound_PlayBattleEffect(0x30); break;
        case 1: Sound_PlayBattleEffect(0x31); break;
        case 2: Sound_PlayBattleEffect(0x32); break;
        }
        soundCueCount = (u8)(soundCueCount + 1);
    }
    if (primaryStageHandled == 0 && Array_ContainsS16(animationEventBuffer, animationEventCount, visualDefinition->primaryStageCue) != 0) {
        primaryStageHandled = 1;
        if (visualDefinition->primaryStageDelay != 0) {
            if (actingUnitActor) UnitActor_SetAnimationPaused(actingUnitActor, primaryStageHandled);
            YIELD(visualDefinition->primaryStageDelay);
            if (actingUnitActor) UnitActor_SetAnimationPaused(actingUnitActor, 0);
        }
    }
    if (secondaryPauseHandled == 0 && Array_ContainsS16(animationEventBuffer, animationEventCount, visualDefinition->secondaryPauseCue) != 0) {
        secondaryPauseHandled = 1;
        if (visualDefinition->secondaryPauseDelay != 0) {
            if (actingUnitActor) UnitActor_SetAnimationPaused(actingUnitActor, secondaryPauseHandled);
            YIELD(visualDefinition->secondaryPauseDelay);
            if (actingUnitActor) UnitActor_SetAnimationPaused(actingUnitActor, 0);
        }
    }
    if (tertiaryPauseHandled == 0 && Array_ContainsS16(animationEventBuffer, animationEventCount, visualDefinition->tertiaryPauseCue) != 0) {
        tertiaryPauseHandled = 1;
        if (visualDefinition->tertiaryPauseDelay != 0) {
            if (actingUnitActor) UnitActor_SetAnimationPaused(actingUnitActor, tertiaryPauseHandled);
            YIELD(visualDefinition->tertiaryPauseDelay);
            if (actingUnitActor) UnitActor_SetAnimationPaused(actingUnitActor, 0);
        }
    }
    if (soundCueSixteenHandled == 0 && Array_ContainsS16(animationEventBuffer, animationEventCount, 0x10) != 0) {
        soundCueSixteenHandled = 1;
        Sound_PlayBattleEffect(0x57);
    }
    if (tileFrameCueFourteenHandled == 0 && Array_ContainsS16(animationEventBuffer, animationEventCount, 0xe) != 0) {
        tileFrameCueFourteenHandled = 1;
        if (UnitActor_IsBelowFlaggedTileSurfaceByUnit(actionContext->unit) != 0) {
            Unit_GetTilePosition(actionContext->unit, &tilePositionPairs[3], &tilePositionPairs[2]);
            UnitActorManager_QueueFrameSequenceAtTile((u8 *)battleContext + 0x3e0 + 0xc000, tilePositionPairs[3], tilePositionPairs[2], Unit_GetFootprintAndRenderVariant(actionContext->unit) != 0, 1);
        }
    }
    if (tileFrameCueThirteenHandled == 0 && Array_ContainsS16(animationEventBuffer, animationEventCount, 0xd) != 0) {
        tileFrameCueThirteenHandled = 1;
        if (UnitActor_IsBelowFlaggedTileSurfaceByUnit(actionContext->unit) != 0) {
            Unit_GetTilePosition(actionContext->unit, &tilePositionPairs[1], &tilePositionPairs[0]);
            UnitActorManager_QueueFrameSequenceAtTile((u8 *)battleContext + 0x3e0 + 0xc000, tilePositionPairs[1], tilePositionPairs[0], Unit_GetFootprintAndRenderVariant(actionContext->unit) != 0, 0);
        }
    }
    if (unitStepCueNineHandled == 0 && Array_ContainsS16(animationEventBuffer, animationEventCount, 9) != 0) {
        unitStepState.stepIndex = 0;
        processUnitSteps = 1;
        unitStepCueNineHandled = 1;
    }
    if (unitStepCueThreeHandled == 0 && Array_ContainsS16(animationEventBuffer, animationEventCount, 3) != 0) {
        if (BattleVisual_FirstUnitResultHasMultiplePresentationSteps(actionContext) != 0) unitStepState.stepIndex = 1;
        processUnitSteps = 1;
        unitStepCueThreeHandled = 1;
    }
    if (processUnitSteps != 0) {
        if (unitStepState.presentationFlags.itemAnimationModeEnabled) {
            if (ItemData_IsTypeFifteenOrSixteen(unitStepState.itemId) != 0 || ItemData_IsTypeSeventeen(unitStepState.itemId) != 0) Sound_PlayBattleEffect(*(u8 *)(ItemData_GetRecord(unitStepState.itemId) + 0xd));
        }
        if (primaryUnitLink != 0 && primaryUnitLink->p1b_4) {
            TaskUserDataAccess *newCurveTask;
            unitStepState.presentationFlags.curveTaskPending = 1;
            unitStepState.arrowCurveData = (u32)primaryUnitLink + 0x1c;
            unitStepState.presentationFlags.arrowCurveStartDelayed = 1;
            newCurveTask = Task_Create(5, BattleVisual_RunArrowCurveTask, 0x1000, 0xa9);
            pendingCurveTask = (u32)newCurveTask;
            newCurveTask->userData = (u32)&unitStepState;
        } else if (Battle_UsesTypeTwentyFourItemArrowCurve(unitStepState.itemId, abilityId) != 0) {
            TaskUserDataAccess *newCurveTask;
            unitStepState.presentationFlags.curveTaskPending = 1;
            unitStepState.arrowCurveData = (u32)primaryUnitLink + 0x1c;
            newCurveTask = Task_Create(5, BattleVisual_RunUnitArrowCurveTask, 0x1000, 0xa9);
            pendingCurveTask = (u32)newCurveTask;
            newCurveTask->userData = (u32)&unitStepState;
        } else if (resources->effectHandle == 0) {
            TaskUserDataAccess *unitStepsTask = Task_Create(5, BattleVisual_RunUnitActionStepsTask, 0x1000, 0xa9);
            unitSteps.task = (u32)unitStepsTask;
            unitStepsTask->userData = (u32)&unitSteps;
        }
    }
    if (itemEffectWaitCueHandled == 0 && Array_ContainsS16(animationEventBuffer, animationEventCount, 1) != 0) {
        itemEffectWaitCueHandled = 1;
        if (actingUnitActor != 0) {
            UnitActor_SetAnimationPaused(actingUnitActor, itemEffectWaitCueHandled);
            w1: if (BattleVisual_IsItemEffectSequenceWaitComplete(&resources->itemEffectCount) == 0 || unitStepState.presentationFlags.curveTaskPending) { YIELD(1); goto w1; }
            UnitActor_SetAnimationPaused(actingUnitActor, 0);
            if (actionContext->presentationMode == 1) {
                UnitActor_UpdateItemVisual(actingUnitActor, resources->animationId, unitStepState.itemId, *(u16 *)((u8 *)primaryUnitLink + 0x9e));
                unitStepState.itemId = *(u16 *)((u8 *)primaryUnitLink + 0x9e);
            }
            if (BattleVisual_FirstUnitResultHasMultiplePresentationSteps(actionContext) != 0) unitStepState.stepIndex = 1;
        }
    }
    if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, actionContext->unit) == 0) goto top;
    if (UnitActor_IsAnimationFinished(actingUnitActor) == 0 && UnitActor_IsAnimationPaused(actingUnitActor) == 0) goto top;
    if (unitStepState.presentationFlags.animationCompletionReportRequested) {
        if (UnitActor_IsAnimationFinished(actingUnitActor) == 0) goto top;
        unitStepState.presentationFlags.animationCompletionReported = 1;
        goto top;
    }
    if (hasActionAnimationId != 0 && (hasActionAnimationId == 0 || !scriptState.scriptControlFlags.actionAnimationHandled)) goto top;
    if (effectStartHandled == 0) {
        EBLOCK(finalEffectRequest);
    }
done:
    Efx_WaitForHandleFinishedOrAbsent(resources->effectHandle, battleContext->task);
    { u8 *battleContextBytes = (u8 *)battleContext; goto other_test;
    other_body: YIELD(1);
    other_test: if (UnitActor_AreAllQueuesEmpty(battleContextBytes + 0x1b8 + 0x9c00) == 0) goto other_body; }
    scriptState.scriptControlFlags.b5 = 1;
    if (pendingCurveTask != 0) {
        goto bit_test;
        bit_body: YIELD(1);
        bit_test: if (unitStepState.presentationFlags.curveTaskPending) goto bit_body;
    }
    EfxElement_SetSceneOffsetScale(0x1000);
    if (unitStepState.pendingEffectHandle != 0) {
        goto object_test;
        object_body: YIELD(1);
        object_test: if (Efx_IsHandleSequenceActive(unitStepState.pendingEffectHandle, 4) != 0) goto object_body;
        Efx_RequestHandleRelease(unitStepState.pendingEffectHandle);
        unitStepState.pendingEffectHandle = 0;
    }
    do { YIELD(1); } while (scriptState.scriptTaskPending != 0);
    w2: if (unitSteps.task != 0) { YIELD(1); goto w2; }
    do { YIELD(1); } while (BattleVisual_IsItemEffectSequenceWaitComplete(&resources->itemEffectCount) == 0);
    BattleEffect_SetActorPaletteTransfersSuppressed(0);
    EfxElement_SetOamSpriteDrawingSuppressed(0);
    do { YIELD(1); } while (gEfxScenePaletteTransitionControlStorage.b2);
    UnitActor_QueueAllAnimationWaits(OTHER);
    {
        s32 queuesEmpty;
        goto investigator_cleanup_cond;
    investigator_cleanup_body:
        YIELD(1);
    investigator_cleanup_cond:
        if (Battle_GetContext() == 0) queuesEmpty = 1;
        else queuesEmpty = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x1b8 + 0x9c00);
        if (queuesEmpty == 0) goto investigator_cleanup_body;
    }
    BattleVisual_ClearActorRenderCopies(&unitStepState);
    goto q_test;
    q_body: YIELD(1);
    q_test: if (BattleVisual_AreTrackedUnitEffectsFinishedOrAbsent(&unitStepState) == 0) goto q_body;
    BattleVisual_ClearTrackedUnitEffects(&unitStepState);
}

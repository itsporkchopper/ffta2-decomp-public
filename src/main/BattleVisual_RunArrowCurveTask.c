#include "types.h"

typedef struct { float x, y, z, w; } ArrowCurvePointF32;
typedef struct { s32 x, y, z; } ArrowOrientationPointFx12;
typedef struct { u8 pad[0x3c]; float parameterLimit; float parameterStep; } ArrowCurveTimingAccess;
typedef struct { u8 pad[0x1b]; u8 facingDirection : 4; u8 pad1b : 4; u8 pad2[0x4e]; u16 animationId; } ArrowUnitLinkAccess;
typedef struct { u8 pad[0xc]; u32 f0c; u8 pad2[2]; } Dummy;
typedef struct { u8 pad[0x10]; u32 f10; u8 pad2[0x5a]; u16 h6a; } Q;
typedef struct { u8 pad[0x12]; u16 h12_0 : 3; u16 scriptVariantIndex : 5; u8 pad2[0x18]; u16 presentationControlFlags; u16 itemId; } ArrowActionContextAccess;
typedef struct { u8 pad[8]; u8 *preparedResources; ArrowActionContextAccess *actionContext; ArrowCurveTimingAccess *curve; u8 *battleContext; u8 pad2[0x10]; u32 arrowCurveStartDelayed : 1; u32 b1 : 1; u32 curveTaskPending : 1; u32 alternateArrowPhaseHandled : 1; u32 brest : 28; } ArrowCurveVisualStateAccess;
typedef struct { u8 pad[8]; ArrowCurveVisualStateAccess *visualState; void (*yield)(s32); } ArrowCurveTaskAccess;
typedef struct { u8 pad[8]; u16 soundId; } ItemEffectSoundAccess;

extern ArrowCurvePointF32 Curve_EvaluatePointF32(void *controlPoints, s32 pointCount, float curveParameter);
extern ArrowOrientationPointFx12 *BattleVisual_GetArrowOrientationIndex(ArrowOrientationPointFx12 *startPointFx12, ArrowOrientationPointFx12 *endPointFx12);
extern s32 BattleVisual_StepArrowOrientation(s32 currentOrientationIndex, s32 desiredOrientationIndex);
extern void Battle_ClearArrowCardInstances(void);
extern void Battle_AppendProjectedArrowCard(s32 worldX, s32 worldHeight, s32 worldZ, u32 alpha, u32 e, u32 orientationIndex);
extern ArrowUnitLinkAccess *Battle_GetPrimaryActionUnitList(ArrowActionContextAccess *f);
extern ArrowUnitLinkAccess *Battle_GetAlternateActionUnitList(ArrowActionContextAccess *f);
extern u32 UnitActor_FindByUnit(void *actorManager, u32 unit);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern void BattleVisual_PresentUnitActionStep(ArrowCurveVisualStateAccess *o, u32 id, u32 a, u32 b);
extern void UnitActor_QueueAnimationByUnit(u32 id, u32 a, u32 b, u32 c, u32 d);
extern void EfxCommon_CreateSingleTargetInstance(u32 v);
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(void *a, u32 b);
extern u32 UnitActor_CollectFirstLayerAnimationEvents(void *eventBuffer, u32 actor);
extern s32 Array_ContainsS16(void *values, u32 valueCount, u32 searchValue);
extern ItemEffectSoundAccess *BattleVisual_FindItemEffectResourceEntry(u32 itemId, u8 *resourceTable);
extern void Sound_PlayBattleEffect(u32 v);
extern void UnitActor_QueueAnimationWaitByUnit(u32 id);
extern s32 UnitActor_IsAnimationFinished(u32 a);

static inline s32 fxr(float *coordinate) {
    float biasedFx12Value;
    if (*coordinate > 0.0f) biasedFx12Value = 0.5f + 4096.0f * *coordinate;
    else biasedFx12Value = 4096.0f * *coordinate - 0.5f;
    return (s32)biasedFx12Value;
}


static inline void conv3(ArrowOrientationPointFx12 *pointFx12Out, ArrowCurvePointF32 *pointF32) {
    s32 zFx12 = fxr(&pointF32->z);
    s32 yFx12 = fxr(&pointF32->y);
    pointFx12Out->x = fxr(&pointF32->x);
    pointFx12Out->y = yFx12;
    pointFx12Out->z = zFx12;
}

#pragma opt_propagation off
void BattleVisual_RunArrowCurveTask(ArrowCurveTaskAccess *task) {
    ArrowCurvePointF32 sampledCurvePoint, previousCurvePoint;
    ArrowOrientationPointFx12 segmentStartPointFx12, segmentEndPointFx12;
    ArrowCurvePointF32 scaledEndPoint, scaledStartPoint;
    u8 animationEvents[0x20];
    ArrowCurveVisualStateAccess *visualState;
    float curveParameter;
    s32 segmentDirection;
    s32 arrowDirectionIndex;
    ArrowUnitLinkAccess *unitLink;
    u32 primaryUnitActor;
    s32 rotationStep;
    s32 spinStepIndex;
    s32 iy;
    u32 targetUnitSlotIndex;
    s32 ly, lz;
    s32 iz;

    visualState = task->visualState;
    if (visualState->arrowCurveStartDelayed) task->yield(3);
    previousCurvePoint = Curve_EvaluatePointF32(visualState->curve, 3, 0.0f);
    sampledCurvePoint = Curve_EvaluatePointF32(visualState->curve, 3, visualState->curve->parameterStep);
    scaledEndPoint.x = 100.0f * sampledCurvePoint.x;
    scaledEndPoint.y = 100.0f * sampledCurvePoint.y;
    scaledEndPoint.z = 100.0f * sampledCurvePoint.z;
    scaledStartPoint.x = 100.0f * previousCurvePoint.x;
    scaledStartPoint.y = 100.0f * previousCurvePoint.y;
    scaledStartPoint.z = 100.0f * previousCurvePoint.z;
    conv3(&segmentStartPointFx12, &scaledStartPoint);
    conv3(&segmentEndPointFx12, &scaledEndPoint);
    arrowDirectionIndex = (s32)BattleVisual_GetArrowOrientationIndex(&segmentStartPointFx12, &segmentEndPointFx12);
    curveParameter = 0.0f;
    goto cond;
body:
    sampledCurvePoint = Curve_EvaluatePointF32(visualState->curve, 3, curveParameter);
    conv3(&segmentStartPointFx12, &previousCurvePoint);
    conv3(&segmentEndPointFx12, &sampledCurvePoint);
    if (0.0f != curveParameter) {
        segmentDirection = (s32)BattleVisual_GetArrowOrientationIndex(&segmentStartPointFx12, &segmentEndPointFx12);
        arrowDirectionIndex = BattleVisual_StepArrowOrientation(arrowDirectionIndex, segmentDirection);
    }
    Battle_ClearArrowCardInstances();
    Battle_AppendProjectedArrowCard((s16)(s32)(100.0f * sampledCurvePoint.x), (s16)(s32)(100.0f * sampledCurvePoint.y), (s16)(s32)(100.0f * sampledCurvePoint.z), 0x1f, 0, arrowDirectionIndex);
    task->yield(1);
    previousCurvePoint = sampledCurvePoint;
    curveParameter = curveParameter + visualState->curve->parameterStep;
cond:
    if (curveParameter < visualState->curve->parameterLimit) goto body;
    unitLink = Battle_GetPrimaryActionUnitList(visualState->actionContext);
    if (visualState->actionContext->presentationControlFlags & 2) {
        if (!visualState->alternateArrowPhaseHandled) {
            primaryUnitActor = UnitActor_FindByUnit(visualState->battleContext + 0x1b8 + 0x9c00, *(u32 *)((u8 *)unitLink + 0x10));
            {
                ArrowUnitLinkAccess *alternateUnitLink = Battle_GetAlternateActionUnitList(visualState->actionContext);
                visualState->alternateArrowPhaseHandled = 1;
                *(u32 *)((u8 *)visualState + 0x10) = (u32)alternateUnitLink + 0x1c;
                BattleVisual_PresentUnitActionStep(visualState, 0, Unit_GetProperty(*(u32 *)((u8 *)alternateUnitLink + 0x10), 2) & 0xff, 0);
            }
            UnitActor_QueueAnimationByUnit(*(u32 *)((u8 *)unitLink + 0x10), unitLink->animationId, unitLink->facingDirection, 0, 0);
            Battle_ClearArrowCardInstances();
            EfxCommon_CreateSingleTargetInstance(Unit_GetProperty(*(u32 *)((u8 *)unitLink + 0x10), 2) & 0xff);
            do {
                task->yield(1);
            } while (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, *(u32 *)((u8 *)unitLink + 0x10)) == 0);
            {
                for (;;) {
                    if (Array_ContainsS16(animationEvents, UnitActor_CollectFirstLayerAnimationEvents(animationEvents, primaryUnitActor), 0) != 0) {
                        ItemEffectSoundAccess *itemEffectEntry = BattleVisual_FindItemEffectResourceEntry(visualState->actionContext->itemId, visualState->preparedResources + 0xc);
                        if (visualState->actionContext->scriptVariantIndex == 0 && itemEffectEntry != 0) Sound_PlayBattleEffect(itemEffectEntry->soundId);
                        UnitActor_QueueAnimationWaitByUnit(*(u32 *)((u8 *)unitLink + 0x10));
                        break;
                    }
                    task->yield(1);
                    if (UnitActor_IsAnimationFinished(primaryUnitActor) != 0) break;
                }
            }
            visualState->arrowCurveStartDelayed = 0;
            BattleVisual_RunArrowCurveTask(task);
            return;
        }
        unitLink = Battle_GetAlternateActionUnitList(visualState->actionContext);
    }
    if (*(u32 *)((u8 *)unitLink + 0x10) != 0) {
        targetUnitSlotIndex = Unit_GetProperty(*(u32 *)((u8 *)unitLink + 0x10), 2) & 0xff;
        BattleVisual_PresentUnitActionStep(visualState, targetUnitSlotIndex, 0, 0);
        Battle_ClearArrowCardInstances();
    } else {
        rotationStep = (arrowDirectionIndex - segmentDirection >= 0) ? -1 : 1;
        Sound_PlayBattleEffect(0x20);
        spinStepIndex = 0;
        goto c2;
    b2:
        Battle_ClearArrowCardInstances();
        Battle_AppendProjectedArrowCard((s16)(s32)(100.0f * sampledCurvePoint.x), (s16)(s32)(100.0f * sampledCurvePoint.y), (s16)(s32)(100.0f * sampledCurvePoint.z), 0x1f, 0, arrowDirectionIndex & 0xff);
        task->yield(1);
        arrowDirectionIndex = arrowDirectionIndex + rotationStep;
        if (arrowDirectionIndex < 0) arrowDirectionIndex = 15;
        if (arrowDirectionIndex > 15) arrowDirectionIndex = 0;
        spinStepIndex++;
    c2:
        if (spinStepIndex < 0xc) goto b2;
    }
    Battle_ClearArrowCardInstances();
    visualState->curveTaskPending = 0;
}

#include "battle_context.h"
#include "battle_action.h"

typedef struct { s32 x, y, z; } ArrowOrientationPointFx12;
typedef struct { u8 pad[8]; u8 *preparedResources; BattleActionResult *actionContext; BattleTileArcResult *curve; BattleContext *battleContext; u8 pad2[0x10]; u32 arrowCurveStartDelayed : 1; u32 b1 : 1; u32 curveTaskPending : 1; u32 alternateArrowPhaseHandled : 1; u32 brest : 28; } ArrowCurveVisualStateAccess;
typedef struct { u8 pad[8]; ArrowCurveVisualStateAccess *visualState; void (*yield)(s32); } ArrowCurveTaskAccess;
typedef struct { u8 pad[8]; u16 soundId; } ItemEffectSoundAccess;

extern void Curve_EvaluatePointF32(BattleArrowCurvePoint *out, BattleArrowCurvePoint *controlPoints, s32 pointCount, float curveParameter);
extern ArrowOrientationPointFx12 *BattleVisual_GetArrowOrientationIndex(ArrowOrientationPointFx12 *startPointFx12, ArrowOrientationPointFx12 *endPointFx12);
extern s32 BattleVisual_StepArrowOrientation(s32 currentOrientationIndex, s32 desiredOrientationIndex);
extern void Battle_ClearArrowCardInstances(void);
extern BattleUnitResult *Battle_GetPrimaryActionUnitList(BattleActionResult *actionResultNode);
extern BattleUnitResult *Battle_GetAlternateActionUnitList(BattleActionResult *actionResultNode);
extern u32 UnitActor_FindByUnit(void *actorManager, u32 unit);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern void BattleVisual_PresentUnitActionStep(ArrowCurveVisualStateAccess *visualState, u32 unitSlotIndex, u32 nextUnitSlot, u32 startIndex);
extern void UnitActor_QueueAnimationByUnit(u32 unit, u32 animationId, u32 facing, u32 flags, u32 forceCacheCleanup);
extern void EfxCommon_CreateSingleTargetInstance(u32 unitSlotIndex);
extern BattleContext *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(void *actorManager, u32 unit);
extern u32 UnitActor_CollectFirstLayerAnimationEvents(void *eventBuffer, u32 actor);
extern s32 Array_ContainsS16(void *values, u32 valueCount, u32 searchValue);
extern ItemEffectSoundAccess *BattleVisual_FindItemEffectResourceEntry(u32 itemId, u8 *resourceTable);
extern void Sound_PlayBattleEffect(u32 soundId);
extern void UnitActor_QueueAnimationWaitByUnit(u32 unit);
extern s32 UnitActor_IsAnimationFinished(u32 actor);

static inline s32 fxr(float *coordinate) {
    float biasedFx12Value;
    if (*coordinate > 0.0f) biasedFx12Value = 0.5f + 4096.0f * *coordinate;
    else biasedFx12Value = 4096.0f * *coordinate - 0.5f;
    return (s32)biasedFx12Value;
}


static inline void conv3(ArrowOrientationPointFx12 *pointFx12Out, BattleArrowCurvePoint *pointF32) {
    s32 zFx12 = fxr(&pointF32->z);
    s32 yFx12 = fxr(&pointF32->y);
    pointFx12Out->x = fxr(&pointF32->x);
    pointFx12Out->y = yFx12;
    pointFx12Out->z = zFx12;
}

#pragma opt_propagation off
void BattleVisual_RunArrowCurveTask(ArrowCurveTaskAccess *task) {
    BattleArrowCurvePoint sampledCurvePoint, previousCurvePoint;
    ArrowOrientationPointFx12 segmentStartPointFx12, segmentEndPointFx12;
    BattleArrowCurvePoint scaledEndPoint, scaledStartPoint;
    u8 animationEvents[0x20];
    ArrowCurveVisualStateAccess *visualState;
    float curveParameter;
    s32 segmentDirection;
    s32 arrowDirectionIndex;
    BattleUnitResult *unitLink;
    u32 primaryUnitActor;
    s32 rotationStep;
    s32 spinStepIndex;
    s32 iy;
    u32 targetUnitSlotIndex;
    s32 ly, lz;
    s32 iz;

    visualState = task->visualState;
    if (visualState->arrowCurveStartDelayed) task->yield(3);
    Curve_EvaluatePointF32(&previousCurvePoint, visualState->curve->points, 3, 0.0f);
    Curve_EvaluatePointF32(&sampledCurvePoint, visualState->curve->points, 3, visualState->curve->parameterStep);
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
    Curve_EvaluatePointF32(&sampledCurvePoint, visualState->curve->points, 3, curveParameter);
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
    if (visualState->actionContext->actionResultFlags & 2) {
        if (!visualState->alternateArrowPhaseHandled) {
            primaryUnitActor = UnitActor_FindByUnit((u8 *)&visualState->battleContext->actorManager, unitLink->unit);
            {
                BattleUnitResult *alternateUnitLink = Battle_GetAlternateActionUnitList(visualState->actionContext);
                visualState->alternateArrowPhaseHandled = 1;
                visualState->curve = &alternateUnitLink->itemArc;
                BattleVisual_PresentUnitActionStep(visualState, 0, Unit_GetProperty(alternateUnitLink->unit, 2) & 0xff, 0);
            }
            UnitActor_QueueAnimationByUnit(unitLink->unit, unitLink->steps[0].presentationAnimationId, unitLink->facingDirection, 0, 0);
            Battle_ClearArrowCardInstances();
            EfxCommon_CreateSingleTargetInstance(Unit_GetProperty(unitLink->unit, 2) & 0xff);
            do {
                task->yield(1);
            } while (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, unitLink->unit) == 0);
            {
                for (;;) {
                    if (Array_ContainsS16(animationEvents, UnitActor_CollectFirstLayerAnimationEvents(animationEvents, primaryUnitActor), 0) != 0) {
                        ItemEffectSoundAccess *itemEffectEntry = BattleVisual_FindItemEffectResourceEntry(visualState->actionContext->primaryWeaponId, visualState->preparedResources + 0xc);
                        if (visualState->actionContext->descriptor.commandId == 0 && itemEffectEntry != 0) Sound_PlayBattleEffect(itemEffectEntry->soundId);
                        UnitActor_QueueAnimationWaitByUnit(unitLink->unit);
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
    if (unitLink->unit != 0) {
        targetUnitSlotIndex = Unit_GetProperty(unitLink->unit, 2) & 0xff;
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

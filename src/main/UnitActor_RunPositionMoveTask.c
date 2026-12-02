#include "types.h"
#include "unit_actor.h"
typedef struct { s32 x, y, z; } FxVector3;
typedef struct { float x, y, z, w; } CurvePointF32;
extern void *UnitActor_GetUnit(void *actor);
extern u32 Unit_GetBattleSlotProperty(void *unit, s32 propertyId);
extern void UnitActor_SetAnimationPaused(void *actor, s32 paused);
extern void UnitActor_SetAnimationFrame(UnitActor *actor, s32 commandIndex);
extern s32 VEC_Distance(FxVector3 *firstVector, FxVector3 *secondVector);
extern void VEC_Subtract(FxVector3 *firstVector, FxVector3 *secondVector, FxVector3 *out);
extern void VEC_Normalize(FxVector3 *src, FxVector3 *out);
extern void VEC_MultAdd(s32 k, FxVector3 *dir, FxVector3 *base, FxVector3 *out);
extern s32 Map_GetMovementSurfaceHeight(s32 worldX, s32 worldZ, u32 movementProfile);
extern s32 Map_AreWorldPositionsSurfaceConnected(s32 firstWorldX, s32 firstWorldZ, s32 secondWorldX, s32 secondWorldZ, u32 movementProfile);
extern BOOL Vector_TestEndpointDiameterDiskXZ(FxVector3 *endpointA, FxVector3 *endpointB, FxVector3 *pointAddress);
extern s32 Vector_GetRemainingDistancePhaseXZ(s32 totalDistance, FxVector3 *startPosition, FxVector3 *currentPosition);
extern s32 FX_Div(s32 numerator, s32 denominator);
extern void Curve_EvaluatePointF32(CurvePointF32 *out, CurvePointF32 *controlPoints, s32 controlPointCount, float parameter);
extern void Mem_Free(void *ptr);
extern BOOL UnitActor_IsWaitingForTask(void *actor);
extern void *List_Remove(void *head, void *node);

typedef struct { s16 destinationX, destinationZ; s32 step; s32 mode; UnitActor *actor; } PositionMoveContext;
typedef struct { u8 p[0xc]; void (*yield)(s32); } TaskYieldAccess;

static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }

typedef struct {
    CurvePointF32 curvePoint;
    FxVector3 curveEndXZ, curveStartXZ, curveSampleXZ, lookAheadPosition, displacement, unitDirection, destination, startPosition, currentPosition;
    CurvePointF32 controlPoints[3];
} PositionMoveWork;

#pragma opt_common_subs off
void UnitActor_RunPositionMoveTask(TaskYieldAccess *task)
{
    PositionMoveContext *context = *(PositionMoveContext **)((u8 *)task + 8);
    u32 movementProfile;
    PositionMoveWork work;
    s32 curveSegmentDistance, curveParameterScale, totalDistance, controlPointCount, heightCurveActive;
    s32 sampleX, sampleZ;
    s32 distancePhase;
    s32 previousDistancePhase;
    s32 animationFrame, progress;
    UnitActor *actor;

    movementProfile = Unit_GetBattleSlotProperty(UnitActor_GetUnit(context->actor), 0x45);
    UnitActor_SetAnimationPaused(context->actor, 1);
    UnitActor_SetAnimationFrame(context->actor, 0);
    work.startPosition.x = context->actor->worldX * 0x1000;
    work.startPosition.z = context->actor->worldZ * 0x1000;
    work.destination.x = context->destinationX * 0x1000;
    work.destination.z = context->destinationZ * 0x1000;
    work.destination.y = 0;
    work.startPosition.y = 0;
    totalDistance = VEC_Distance(&work.startPosition, &work.destination);
    VEC_Subtract(&work.destination, &work.startPosition, &work.displacement);
    VEC_Normalize(&work.displacement, &work.unitDirection);
    animationFrame = 0;
    previousDistancePhase = -1;
    heightCurveActive = 0;
    progress = 0;
    for (;;) {
        if (progress > 0x1000) progress = 0x1000;
        VEC_MultAdd(progress, &work.displacement, &work.startPosition, &work.currentPosition);
        context->actor->worldX = work.currentPosition.x >> 12;
        context->actor->worldHeight = Map_GetMovementSurfaceHeight(context->actor->worldX, context->actor->worldZ, movementProfile);
        context->actor->worldZ = work.currentPosition.z >> 12;
        if (heightCurveActive == 0) {
            VEC_MultAdd(0x10000, &work.unitDirection, &work.currentPosition, &work.lookAheadPosition);
            if (Vector_TestEndpointDiameterDiskXZ(&work.startPosition, &work.destination, &work.lookAheadPosition) == 0) work.lookAheadPosition = work.destination;
            distancePhase = Vector_GetRemainingDistancePhaseXZ(totalDistance, &work.startPosition, &work.currentPosition);
            if (previousDistancePhase != distancePhase) animationFrame = (animationFrame + 1) & 3;
            sampleX = work.lookAheadPosition.x >> 12;
            sampleZ = work.lookAheadPosition.z >> 12;
            Map_GetMovementSurfaceHeight((s16)sampleX, (s16)sampleZ, movementProfile);
            switch (context->mode) {
            case 1:
                actor = context->actor;
                if (Map_AreWorldPositionsSurfaceConnected((s16)sampleX, (s16)sampleZ, actor->worldX, actor->worldZ, movementProfile) == 0) {
                    s32 lookAheadX;
                    VEC_MultAdd(0x20000, &work.unitDirection, &work.currentPosition, &work.lookAheadPosition);
                    if (Vector_TestEndpointDiameterDiskXZ(&work.startPosition, &work.destination, &work.lookAheadPosition) == 0) work.lookAheadPosition = work.destination;
                    work.curveStartXZ = work.currentPosition; work.curveStartXZ.y = 0;
                    work.curveEndXZ = work.lookAheadPosition; work.curveEndXZ.y = 0;
                    curveSegmentDistance = VEC_Distance(&work.curveStartXZ, &work.curveEndXZ);
                    heightCurveActive = 1;
                    controlPointCount = 3;
                    curveParameterScale = 0x2000;
                    work.controlPoints[0].x = (float)context->actor->worldX / 100.0f;
                    work.controlPoints[0].y = (float)context->actor->worldHeight / 100.0f;
                    work.controlPoints[0].z = (float)context->actor->worldHeight / 100.0f;
                    lookAheadX = work.lookAheadPosition.x;
                    work.controlPoints[2].x = (float)lookAheadX / 4096.0f / 100.0f;
                    work.controlPoints[2].y = (float)Map_GetMovementSurfaceHeight((s16)(lookAheadX >> 12), (s16)(work.lookAheadPosition.z >> 12), movementProfile) / 100.0f;
                    work.controlPoints[2].z = (float)work.lookAheadPosition.z / 4096.0f / 100.0f;
                    work.controlPoints[1].x = (work.controlPoints[2].x - work.controlPoints[0].x) / 2.0f;
                    work.controlPoints[1].z = (work.controlPoints[2].z - work.controlPoints[0].z) / 2.0f;
                    if (work.controlPoints[2].y > work.controlPoints[0].y) work.controlPoints[1].y = 0.16f + work.controlPoints[2].y; else work.controlPoints[1].y = 0.16f + work.controlPoints[0].y;
#ifndef __MWERKS__
                    /* Three-point interpolation also reads the fourth coordinates. */
                    work.controlPoints[0].w = 0.0f;
                    work.controlPoints[1].w = 0.0f;
                    work.controlPoints[2].w = 0.0f;
#endif
                    if (previousDistancePhase == distancePhase) animationFrame++;
                    if ((animationFrame & 1) == 0) animationFrame++;
                    animationFrame &= 3;
                }
                break;
            case 2:
                actor = context->actor;
                if (Map_AreWorldPositionsSurfaceConnected((s16)sampleX, (s16)sampleZ, actor->worldX, actor->worldZ, movementProfile) == 0) {
                    s32 lookAheadX;
                    VEC_MultAdd(0x20000, &work.unitDirection, &work.currentPosition, &work.lookAheadPosition);
                    if (Vector_TestEndpointDiameterDiskXZ(&work.startPosition, &work.destination, &work.lookAheadPosition) == 0) work.lookAheadPosition = work.destination;
                    work.curveStartXZ = work.currentPosition; work.curveStartXZ.y = 0;
                    work.curveEndXZ = work.lookAheadPosition; work.curveEndXZ.y = 0;
                    curveSegmentDistance = VEC_Distance(&work.curveStartXZ, &work.curveEndXZ);
                    heightCurveActive = 1;
                    controlPointCount = 2;
                    curveParameterScale = 0x1000;
                    work.controlPoints[0].x = (float)context->actor->worldX / 100.0f;
                    work.controlPoints[0].y = (float)context->actor->worldHeight / 100.0f;
                    work.controlPoints[0].z = (float)context->actor->worldHeight / 100.0f;
                    lookAheadX = work.lookAheadPosition.x;
                    work.controlPoints[1].x = (float)lookAheadX / 4096.0f / 100.0f;
                    work.controlPoints[1].y = (float)Map_GetMovementSurfaceHeight((s16)(lookAheadX >> 12), (s16)(work.lookAheadPosition.z >> 12), movementProfile) / 100.0f;
                    work.controlPoints[1].z = (float)work.lookAheadPosition.z / 4096.0f / 100.0f;
                    if (previousDistancePhase == distancePhase) animationFrame++;
                    if ((animationFrame & 1) == 0) animationFrame++;
                    animationFrame &= 3;
                }
                break;
            default:
                break;
            }
            previousDistancePhase = distancePhase;
        }
        UnitActor_SetAnimationFrame(context->actor, (u16)(s16)animationFrame);
        if (heightCurveActive != 0) {
            if (Vector_TestEndpointDiameterDiskXZ(&work.curveStartXZ, &work.curveEndXZ, &work.currentPosition) == 0) {
                heightCurveActive = 0;
                animationFrame++;
            } else {
                s32 curveProgress;
                work.curveSampleXZ = work.currentPosition; work.curveSampleXZ.y = 0;
                curveProgress = VEC_Distance(&work.curveSampleXZ, &work.curveStartXZ);
                curveProgress = FX_Div(curveProgress, curveSegmentDistance);
                Curve_EvaluatePointF32(&work.curvePoint, work.controlPoints, controlPointCount, (float)fxm(curveProgress, curveParameterScale) / 4096.0f);
                context->actor->worldHeight = (s16)(s32)(100.0f * work.curvePoint.y);
            }
        }
        task->yield(1);
        if (progress < 0x1000) { progress += context->step; continue; }
        break;
    }
    UnitActor_SetAnimationFrame(context->actor, 0);
    actor = context->actor;
    Mem_Free(context);
    for (;;) {
        if (UnitActor_IsWaitingForTask(actor) != 0) break;
        task->yield(1);
    }
    actor->commandHead->flags = 0;
    actor->commandHead = List_Remove(actor->commandHead, actor->commandHead);
}

#include "types.h"
typedef struct { s32 x, y, z; } FxVector3;
typedef struct { float a, height, c, d; } CurvePointAccess;
extern void *UnitActor_GetUnit(void *o);
extern u32 Unit_GetBattleSlotProperty(void *o, s32 n);
extern void UnitActor_SetAnimationPaused(void *o, s32 v);
extern void UnitActor_SetAnimationFrame(void *o, u32 v);
extern s32 VEC_Distance(FxVector3 *a, FxVector3 *b);
extern void VEC_Subtract(FxVector3 *a, FxVector3 *b, FxVector3 *out);
extern void VEC_Normalize(FxVector3 *a, FxVector3 *out);
extern void VEC_MultAdd(s32 t, FxVector3 *dir, FxVector3 *base, FxVector3 *out);
extern s32 Map_GetMovementSurfaceHeight(s32 x, s32 y, u32 t);
extern s32 Map_AreWorldPositionsSurfaceConnected(s32 a, s32 b, s32 c, s32 d, u32 t);
extern BOOL Vector_TestEndpointDiameterDiskXZ(FxVector3 *a, FxVector3 *b, FxVector3 *c);
extern s32 Vector_GetRemainingDistancePhaseXZ(s32 ang, FxVector3 *a, FxVector3 *b);
extern s32 FX_Div(s32 a, s32 b);
extern void Curve_EvaluatePointF32(CurvePointAccess *out, CurvePointAccess *p, s32 n, float t);
extern void Mem_Free(void *o);
extern BOOL UnitActor_IsWaitingForTask(void *o);
extern void *List_Remove(void *a, void *b);

typedef struct {
    u8 p0[0x30]; s16 x; s16 z; s16 y; u8 p1[0xc4 - 0x36]; struct { u8 p[0x12]; u16 flags; } *commandHead;
} ActorMoveAccess;
typedef struct { s16 x, y; s32 step; s32 mode; ActorMoveAccess *actor; } PositionMoveContext;
typedef struct { u8 p[0xc]; void (*yield)(s32); } TaskYieldAccess;

static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }

typedef struct {
    CurvePointAccess curvePoint;
    FxVector3 curveEndXZ, curveStartXZ, curveSampleXZ, lookAheadPosition, displacement, unitDirection, destination, startPosition, currentPosition;
    float p[12];
} PositionMoveWork;

#pragma opt_common_subs off
void UnitActor_RunPositionMoveTask(TaskYieldAccess *task)
{
    PositionMoveContext *context = *(PositionMoveContext **)((u8 *)task + 8);
    u32 t;
    PositionMoveWork work;
    s32 curveSegmentDistance, curveParameterScale, totalDistance, controlPointCount, heightCurveActive;
    s32 sampleX, sampleZ;
    s32 distancePhase;
    s32 previousDistancePhase;
    s32 idx, progress;
    ActorMoveAccess *actor;

    t = Unit_GetBattleSlotProperty(UnitActor_GetUnit(context->actor), 0x45);
    UnitActor_SetAnimationPaused(context->actor, 1);
    UnitActor_SetAnimationFrame(context->actor, 0);
    work.startPosition.x = context->actor->x << 12;
    work.startPosition.z = context->actor->y << 12;
    work.destination.x = context->x << 12;
    work.destination.z = context->y << 12;
    work.destination.y = 0;
    work.startPosition.y = 0;
    totalDistance = VEC_Distance(&work.startPosition, &work.destination);
    VEC_Subtract(&work.destination, &work.startPosition, &work.displacement);
    VEC_Normalize(&work.displacement, &work.unitDirection);
    idx = 0;
    previousDistancePhase = -1;
    heightCurveActive = 0;
    progress = 0;
    for (;;) {
        if (progress > 0x1000) progress = 0x1000;
        VEC_MultAdd(progress, &work.displacement, &work.startPosition, &work.currentPosition);
        context->actor->x = work.currentPosition.x >> 12;
        context->actor->z = Map_GetMovementSurfaceHeight(context->actor->x, context->actor->y, t);
        context->actor->y = work.currentPosition.z >> 12;
        if (heightCurveActive == 0) {
            VEC_MultAdd(0x10000, &work.unitDirection, &work.currentPosition, &work.lookAheadPosition);
            if (Vector_TestEndpointDiameterDiskXZ(&work.startPosition, &work.destination, &work.lookAheadPosition) == 0) work.lookAheadPosition = work.destination;
            distancePhase = Vector_GetRemainingDistancePhaseXZ(totalDistance, &work.startPosition, &work.currentPosition);
            if (previousDistancePhase != distancePhase) idx = (idx + 1) & 3;
            sampleX = work.lookAheadPosition.x >> 12;
            sampleZ = work.lookAheadPosition.z >> 12;
            Map_GetMovementSurfaceHeight((s16)sampleX, (s16)sampleZ, t);
            switch (context->mode) {
            case 1:
                actor = context->actor;
                if (Map_AreWorldPositionsSurfaceConnected((s16)sampleX, (s16)sampleZ, actor->x, actor->y, t) == 0) {
                    s32 xs;
                    VEC_MultAdd(0x20000, &work.unitDirection, &work.currentPosition, &work.lookAheadPosition);
                    if (Vector_TestEndpointDiameterDiskXZ(&work.startPosition, &work.destination, &work.lookAheadPosition) == 0) work.lookAheadPosition = work.destination;
                    work.curveStartXZ = work.currentPosition; work.curveStartXZ.y = 0;
                    work.curveEndXZ = work.lookAheadPosition; work.curveEndXZ.y = 0;
                    curveSegmentDistance = VEC_Distance(&work.curveStartXZ, &work.curveEndXZ);
                    heightCurveActive = 1;
                    controlPointCount = 3;
                    curveParameterScale = 0x2000;
                    work.p[0] = (float)context->actor->x / 100.0f;
                    work.p[1] = (float)context->actor->z / 100.0f;
                    work.p[2] = (float)context->actor->z / 100.0f;
                    xs = work.lookAheadPosition.x;
                    work.p[8] = (float)xs / 4096.0f / 100.0f;
                    work.p[9] = (float)Map_GetMovementSurfaceHeight((xs << 4) >> 16, (work.lookAheadPosition.z << 4) >> 16, t) / 100.0f;
                    work.p[10] = (float)work.lookAheadPosition.z / 4096.0f / 100.0f;
                    work.p[4] = (work.p[8] - work.p[0]) / 2.0f;
                    work.p[6] = (work.p[10] - work.p[2]) / 2.0f;
                    if (work.p[9] > work.p[1]) work.p[5] = 0.16f + work.p[9]; else work.p[5] = 0.16f + work.p[1];
                    if (previousDistancePhase == distancePhase) idx++;
                    if ((idx & 1) == 0) idx++;
                    idx &= 3;
                }
                break;
            case 2:
                actor = context->actor;
                if (Map_AreWorldPositionsSurfaceConnected((s16)sampleX, (s16)sampleZ, actor->x, actor->y, t) == 0) {
                    s32 xs;
                    VEC_MultAdd(0x20000, &work.unitDirection, &work.currentPosition, &work.lookAheadPosition);
                    if (Vector_TestEndpointDiameterDiskXZ(&work.startPosition, &work.destination, &work.lookAheadPosition) == 0) work.lookAheadPosition = work.destination;
                    work.curveStartXZ = work.currentPosition; work.curveStartXZ.y = 0;
                    work.curveEndXZ = work.lookAheadPosition; work.curveEndXZ.y = 0;
                    curveSegmentDistance = VEC_Distance(&work.curveStartXZ, &work.curveEndXZ);
                    heightCurveActive = 1;
                    controlPointCount = 2;
                    curveParameterScale = 0x1000;
                    work.p[0] = (float)context->actor->x / 100.0f;
                    work.p[1] = (float)context->actor->z / 100.0f;
                    work.p[2] = (float)context->actor->z / 100.0f;
                    xs = work.lookAheadPosition.x;
                    work.p[4] = (float)xs / 4096.0f / 100.0f;
                    work.p[5] = (float)Map_GetMovementSurfaceHeight((xs << 4) >> 16, (work.lookAheadPosition.z << 4) >> 16, t) / 100.0f;
                    work.p[6] = (float)work.lookAheadPosition.z / 4096.0f / 100.0f;
                    if (previousDistancePhase == distancePhase) idx++;
                    if ((idx & 1) == 0) idx++;
                    idx &= 3;
                }
                break;
            default:
                break;
            }
            previousDistancePhase = distancePhase;
        }
        UnitActor_SetAnimationFrame(context->actor, (u16)(s16)idx);
        if (heightCurveActive != 0) {
            if (Vector_TestEndpointDiameterDiskXZ(&work.curveStartXZ, &work.curveEndXZ, &work.currentPosition) == 0) {
                heightCurveActive = 0;
                idx++;
            } else {
                s32 curveProgress;
                work.curveSampleXZ = work.currentPosition; work.curveSampleXZ.y = 0;
                curveProgress = VEC_Distance(&work.curveSampleXZ, &work.curveStartXZ);
                curveProgress = FX_Div(curveProgress, curveSegmentDistance);
                Curve_EvaluatePointF32(&work.curvePoint, (CurvePointAccess *)work.p, controlPointCount, (float)fxm(curveProgress, curveParameterScale) / 4096.0f);
                context->actor->z = (s16)(s32)(100.0f * work.curvePoint.height);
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

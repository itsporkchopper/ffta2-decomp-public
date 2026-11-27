#include "types.h"

typedef struct { float x, y, z, w; } V4;
typedef struct { s32 x, y, z; } I3;
typedef struct { u8 pad[0x3c]; float parameterLimit; float parameterStep; } ArrowCurveTimingAccess;
typedef struct { u8 pad[0x1b]; u8 b1b : 4; u8 pad1b : 4; u8 pad2[0x4e]; u16 animationId; } ArrowUnitLinkAccess;
typedef struct { u8 pad[0xc]; u32 f0c; u8 pad2[2]; } Dummy;
typedef struct { u8 pad[0x10]; u32 f10; u8 pad2[0x5a]; u16 h6a; } Q;
typedef struct { u8 pad[0x12]; u16 h12_0 : 3; u16 h12_3 : 5; u8 pad2[0x18]; u16 h2c; u16 itemId; } ArrowActionContextAccess;
typedef struct { u8 pad[8]; u8 *preparedResources; ArrowActionContextAccess *actionContext; ArrowCurveTimingAccess *curve; u8 *battleContext; u8 pad2[0x10]; u32 b0 : 1; u32 b1 : 1; u32 curveTaskPending : 1; u32 b3 : 1; u32 brest : 28; } ArrowCurveVisualStateAccess;
typedef struct { u8 pad[8]; ArrowCurveVisualStateAccess *visualState; void (*yield)(s32); } ArrowCurveTaskAccess;
typedef struct { u8 pad[8]; u16 soundId; } ItemEffectSoundAccess;

extern V4 Curve_EvaluatePointF32(void *obj, s32 mode, float t);
extern I3 *BattleVisual_GetArrowOrientationIndex(I3 *a, I3 *b);
extern s32 BattleVisual_StepArrowOrientation(s32 a, s32 b);
extern void Battle_ClearArrowCardInstances(void);
extern void Battle_AppendProjectedArrowCard(s32 a, s32 b, s32 c, u32 d, u32 e, u32 f);
extern ArrowUnitLinkAccess *Battle_GetPrimaryActionUnitList(ArrowActionContextAccess *f);
extern ArrowUnitLinkAccess *Battle_GetAlternateActionUnitList(ArrowActionContextAccess *f);
extern u32 UnitActor_FindByUnit(void *a, u32 b);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern void BattleVisual_PresentUnitActionStep(ArrowCurveVisualStateAccess *o, u32 id, u32 a, u32 b);
extern void UnitActor_QueueAnimationByUnit(u32 id, u32 a, u32 b, u32 c, u32 d);
extern void EfxCommon_CreateSingleTargetInstance(u32 v);
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(void *a, u32 b);
extern u32 UnitActor_CollectFirstLayerAnimationEvents(void *a, u32 b);
extern s32 Array_ContainsS16(void *a, u32 b, u32 c);
extern ItemEffectSoundAccess *BattleVisual_FindItemEffectResourceEntry(u32 a, u8 *b);
extern void Sound_PlayBattleEffect(u32 v);
extern void UnitActor_QueueAnimationWaitByUnit(u32 id);
extern s32 UnitActor_IsAnimationFinished(u32 a);

static inline s32 fxr(float *p) {
    float v;
    if (*p > 0.0f) v = 0.5f + 4096.0f * *p;
    else v = 4096.0f * *p - 0.5f;
    return (s32)v;
}


static inline void conv3(I3 *d, V4 *v) {
    s32 z = fxr(&v->z);
    s32 y = fxr(&v->y);
    d->x = fxr(&v->x);
    d->y = y;
    d->z = z;
}

#pragma opt_propagation off
void BattleVisual_RunArrowCurveTask(ArrowCurveTaskAccess *task) {
    V4 vb, va;
    I3 ia, ib;
    V4 sb, sa;
    u8 buf[0x20];
    ArrowCurveVisualStateAccess *visualState;
    float t;
    s32 segmentDirection;
    s32 arrowDirectionIndex;
    ArrowUnitLinkAccess *unitLink;
    u32 actor;
    s32 rotationStep;
    s32 i;
    s32 iy;
    u32 id;
    s32 ly, lz;
    s32 iz;

    visualState = task->visualState;
    if (visualState->b0) task->yield(3);
    va = Curve_EvaluatePointF32(visualState->curve, 3, 0.0f);
    vb = Curve_EvaluatePointF32(visualState->curve, 3, visualState->curve->parameterStep);
    sb.x = 100.0f * vb.x;
    sb.y = 100.0f * vb.y;
    sb.z = 100.0f * vb.z;
    sa.x = 100.0f * va.x;
    sa.y = 100.0f * va.y;
    sa.z = 100.0f * va.z;
    conv3(&ia, &sa);
    conv3(&ib, &sb);
    arrowDirectionIndex = (s32)BattleVisual_GetArrowOrientationIndex(&ia, &ib);
    t = 0.0f;
    goto cond;
body:
    vb = Curve_EvaluatePointF32(visualState->curve, 3, t);
    conv3(&ia, &va);
    conv3(&ib, &vb);
    if (0.0f != t) {
        segmentDirection = (s32)BattleVisual_GetArrowOrientationIndex(&ia, &ib);
        arrowDirectionIndex = BattleVisual_StepArrowOrientation(arrowDirectionIndex, segmentDirection);
    }
    Battle_ClearArrowCardInstances();
    Battle_AppendProjectedArrowCard((s16)(s32)(100.0f * vb.x), (s16)(s32)(100.0f * vb.y), (s16)(s32)(100.0f * vb.z), 0x1f, 0, arrowDirectionIndex);
    task->yield(1);
    va = vb;
    t = t + visualState->curve->parameterStep;
cond:
    if (t < visualState->curve->parameterLimit) goto body;
    unitLink = Battle_GetPrimaryActionUnitList(visualState->actionContext);
    if (visualState->actionContext->h2c & 2) {
        if (!visualState->b3) {
            actor = UnitActor_FindByUnit(visualState->battleContext + 0x1b8 + 0x9c00, *(u32 *)((u8 *)unitLink + 0x10));
            {
                ArrowUnitLinkAccess *e2 = Battle_GetAlternateActionUnitList(visualState->actionContext);
                visualState->b3 = 1;
                *(u32 *)((u8 *)visualState + 0x10) = (u32)e2 + 0x1c;
                BattleVisual_PresentUnitActionStep(visualState, 0, Unit_GetProperty(*(u32 *)((u8 *)e2 + 0x10), 2) & 0xff, 0);
            }
            UnitActor_QueueAnimationByUnit(*(u32 *)((u8 *)unitLink + 0x10), unitLink->animationId, unitLink->b1b, 0, 0);
            Battle_ClearArrowCardInstances();
            EfxCommon_CreateSingleTargetInstance(Unit_GetProperty(*(u32 *)((u8 *)unitLink + 0x10), 2) & 0xff);
            do {
                task->yield(1);
            } while (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, *(u32 *)((u8 *)unitLink + 0x10)) == 0);
            {
                for (;;) {
                    if (Array_ContainsS16(buf, UnitActor_CollectFirstLayerAnimationEvents(buf, actor), 0) != 0) {
                        ItemEffectSoundAccess *v = BattleVisual_FindItemEffectResourceEntry(visualState->actionContext->itemId, visualState->preparedResources + 0xc);
                        if (visualState->actionContext->h12_3 == 0 && v != 0) Sound_PlayBattleEffect(v->soundId);
                        UnitActor_QueueAnimationWaitByUnit(*(u32 *)((u8 *)unitLink + 0x10));
                        break;
                    }
                    task->yield(1);
                    if (UnitActor_IsAnimationFinished(actor) != 0) break;
                }
            }
            visualState->b0 = 0;
            BattleVisual_RunArrowCurveTask(task);
            return;
        }
        unitLink = Battle_GetAlternateActionUnitList(visualState->actionContext);
    }
    if (*(u32 *)((u8 *)unitLink + 0x10) != 0) {
        id = Unit_GetProperty(*(u32 *)((u8 *)unitLink + 0x10), 2) & 0xff;
        BattleVisual_PresentUnitActionStep(visualState, id, 0, 0);
        Battle_ClearArrowCardInstances();
    } else {
        rotationStep = (arrowDirectionIndex - segmentDirection >= 0) ? -1 : 1;
        Sound_PlayBattleEffect(0x20);
        i = 0;
        goto c2;
    b2:
        Battle_ClearArrowCardInstances();
        Battle_AppendProjectedArrowCard((s16)(s32)(100.0f * vb.x), (s16)(s32)(100.0f * vb.y), (s16)(s32)(100.0f * vb.z), 0x1f, 0, arrowDirectionIndex & 0xff);
        task->yield(1);
        arrowDirectionIndex = arrowDirectionIndex + rotationStep;
        if (arrowDirectionIndex < 0) arrowDirectionIndex = 15;
        if (arrowDirectionIndex > 15) arrowDirectionIndex = 0;
        i++;
    c2:
        if (i < 0xc) goto b2;
    }
    Battle_ClearArrowCardInstances();
    visualState->curveTaskPending = 0;
}

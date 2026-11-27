#include "types.h"
typedef struct { s32 x, y, z; } FxVector3;
extern void *UnitActor_GetUnit(void *actor);
extern u32 Unit_GetBattleSlotProperty(void *unit, s32 propertyId);
extern u32 Unit_GetProperty(void *unit, s32 propertyId);
extern void UnitActor_GetTilePosition(void *actor, u8 *tileXOut, u8 *tileYOut);
extern s32 Dir_FromDelta(s32 deltaX, s32 deltaY);
extern s32 UnitActor_GetDirection(void *actor);
extern s32 UnitActor_GetRelativeDirectionAnimationFlags(s32 movementDirection, s32 facingDirection);
extern s32 Unit_GetDisplacementAnimationId(void *unit);
extern s32 Unit_GetStateAnimationId(void *unit);
extern void UnitActor_QueueAnimation(void *actorManager, void *actor, u32 animationId, u32 facingDirection, u32 animationFlags, u32 forceCacheCleanup, u32 prepend);
extern void UnitActor_QueueAnimationWait(void *actorManager, void *actor, s32 prepend);
extern void UnitActor_SetAnimationPaused(void *actor, s32 paused);
extern void UnitActor_SetVisible(void *actor, s32 visible);
extern s32 Map_AreWorldPositionsSurfaceConnected(s16 startWorldX, s16 startWorldZ, s16 endWorldX, s16 endWorldZ, void *movementSurfaceParameters);
extern s32 Map_GetMovementSurfaceHeight(s32 x, s32 worldZ, void *movementSurfaceParameters);
extern void VEC_Subtract(FxVector3 *leftVector, FxVector3 *rightVector, FxVector3 *resultVector);
extern void VEC_MultAdd(s32 factorFx12, FxVector3 *directionVector, FxVector3 *baseVector, FxVector3 *resultVector);
extern s32 FX_Div(s32 numeratorFx12, s32 denominatorFx12);
extern void UnitActor_SetColor(void *actor, u32 vertexColorBgr555);
extern void UnitActor_SetAlpha(void *actor, u32 alpha);
extern BOOL UnitActor_IsWaitingForTask(void *actor);
extern void Sound_PlayBattleEffect(s32 soundId);
extern s32 Unit_GetDataProperty(void *unit, s32 propertyId);
extern void BattleVisual_QueueUnitValueIndicator(void *unit, s32 value, s32 c, s32 d);
extern void BattleVisual_QueueUnitIndicatorAtPosition(s32 indicatorKind, void *renderPosition, u32 unitSlotCode);
extern void Mem_Free(void *allocation);
extern void *List_Remove(void *head, void *node);

typedef struct { u8 p[0x12]; u16 flags; } CommandFlagsAccess;
typedef struct {
    u8 p0[0x30]; s16 worldX, worldHeight, worldZ; u8 p1[6]; u16 projectedX, projectedY, projectedDepth; u8 p2[0xc4 - 0x42]; CommandFlagsAccess *commandHead; u8 p3[0xf4 - 0xc8]; u8 ff4;
} ActorDisplacementAccess;
typedef struct { u16 projectedX, projectedY, projectedDepth; } DisplacementSavedRenderPositionHalfwords;
typedef struct { void *manager; ActorDisplacementAccess *actor; s8 targetTileX; s8 targetTileY; s16 m; void (*callback)(void *, void *, void *); void *callbackContext; } DisplacementContext;
typedef struct { u8 p[0xc]; void (*yield)(s32); } TaskYieldAccess;

static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }

#pragma opt_lifetimes off
#pragma opt_propagation off
void UnitActor_RunDisplacementTask(TaskYieldAccess *task)
{
    s32 r4;
    DisplacementContext *context = *(DisplacementContext **)((u8 *)task + 8);
    u32 movementSurfaceParametersAddress;
    s32 surfaceHeight;
    s16 startWorldX;
    s16 startWorldZ;
    s16 targetWorldX;
    s16 targetWorldZ;
    s32 r7;
    s32 r8;
    s32 r9;
    u8 startTileX, startTileY;
    u16 savedRenderPosition[3];
    FxVector3 startPositionFx12, targetPositionFx12, interpolatedPositionFx12, displacementVectorFx12;
    s32 currentHeight;


    context->actor->ff4 |= 0x80;
    movementSurfaceParametersAddress = Unit_GetBattleSlotProperty(UnitActor_GetUnit(context->actor), 0x45);
    UnitActor_GetTilePosition(context->actor, &startTileX, &startTileY);
    r4 = Dir_FromDelta((s8)(context->targetTileX - startTileX), (s8)(context->targetTileY - startTileY));
    r7 = UnitActor_GetRelativeDirectionAnimationFlags(r4, UnitActor_GetDirection(context->actor));
    r4 = Unit_GetDisplacementAnimationId(UnitActor_GetUnit(context->actor));
    UnitActor_QueueAnimation(context->manager, context->actor, r4, UnitActor_GetDirection(context->actor), (r7 | 0x82) & 0xff, 0, 1);
    targetWorldX = (s16)(context->targetTileX * 32 + 16);
    targetWorldZ = (s16)(context->targetTileY * 32 + 16);
    startWorldX = (s16)(startTileX * 32 + 16);
    startWorldZ = (s16)(startTileY * 32 + 16);
    r7 = Map_AreWorldPositionsSurfaceConnected(startWorldX, startWorldZ, targetWorldX, targetWorldZ, (void *)movementSurfaceParametersAddress);
    startPositionFx12.x = startWorldX << 12;
    startPositionFx12.z = startWorldZ << 12;
    targetPositionFx12.x = targetWorldX << 12;
    targetPositionFx12.z = targetWorldZ << 12;
    startPositionFx12.y = 0;
    targetPositionFx12.y = 0;
    VEC_Subtract(&targetPositionFx12, &startPositionFx12, &displacementVectorFx12);
    r8 = 0;
    goto lc;
lb:
    VEC_MultAdd(r8, &displacementVectorFx12, &startPositionFx12, &interpolatedPositionFx12);
    context->actor->worldX = interpolatedPositionFx12.x >> 12;
    context->actor->worldZ = interpolatedPositionFx12.z >> 12;
    surfaceHeight = Map_GetMovementSurfaceHeight(context->actor->worldX, context->actor->worldZ, (void *)movementSurfaceParametersAddress);
    if (r7 != 0 || surfaceHeight > context->actor->worldHeight) context->actor->worldHeight = surfaceHeight;
    task->yield(1);
    r8 += 0x333;
lc:
    if (r8 <= 0x1000) goto lb;
    context->actor->worldX = targetWorldX;
    context->actor->worldZ = targetWorldZ;
    if (r7 != 0) {
        r4 = 1;
        w1:
        if (UnitActor_IsWaitingForTask(context->actor) == 0) { task->yield(r4); goto w1; }
        UnitActor_SetAnimationPaused(context->actor, 0);
        UnitActor_QueueAnimationWait(context->manager, context->actor, 1);
        goto end;
    }
    {
        ActorDisplacementAccess *actor = context->actor;
        r7 = 0;
        *(DisplacementSavedRenderPositionHalfwords *)savedRenderPosition = *(DisplacementSavedRenderPositionHalfwords *)&actor->projectedX;
    }
    r8 = context->actor->worldHeight << 12;
    if (context->m < 0) {
        r9 = r8 - (surfaceHeight << 12);
        Sound_PlayBattleEffect(Unit_GetDataProperty(UnitActor_GetUnit(context->actor), 0x7d));
l1:
        currentHeight = r8 >> 12;
        if (surfaceHeight < currentHeight) {
            s32 grayscaleIntensityFx12;
            context->actor->worldHeight = currentHeight;
            r7 += 0xfae;
            r8 -= r7;
            grayscaleIntensityFx12 = FX_Div(r8 - (surfaceHeight << 12), r9);
            grayscaleIntensityFx12 = (s32)(((s64)grayscaleIntensityFx12 * 0x1f000 + 0x800) >> 12);
            if (grayscaleIntensityFx12 < 0) grayscaleIntensityFx12 = 0;
            r4 = grayscaleIntensityFx12 >> 12;
            UnitActor_SetColor(context->actor, (u16)(r4 | (r4 << 5) | (r4 << 10)));
            if (r4 < 8) r4 = 8;
            UnitActor_SetAlpha(context->actor, r4 & 0xff);
            task->yield(1);
            goto l1;
        }
        goto end;
    }
    if (context->m == 0 && *(u8 *)movementSurfaceParametersAddress == 2) goto special;
    r4 = 1;
l2:
    currentHeight = r8 >> 12;
    if (surfaceHeight < currentHeight) {
        context->actor->worldHeight = currentHeight;
        r7 += 0xfae;
        r8 -= r7;
        task->yield(r4);
        goto l2;
    }
    context->actor->worldHeight = Map_GetMovementSurfaceHeight(context->actor->worldX, context->actor->worldZ, (void *)movementSurfaceParametersAddress);
    r4 = context->m;
    if (r4 == 0 && context->callback == 0) goto ac00;
    if (context->callback == 0) BattleVisual_QueueUnitValueIndicator(UnitActor_GetUnit(context->actor), r4, 0, 0);
    UnitActor_SetAnimationPaused(context->actor, 0);
    Sound_PlayBattleEffect(0x12);
    r4 = Unit_GetStateAnimationId(UnitActor_GetUnit(context->actor));
    UnitActor_QueueAnimation(context->manager, context->actor, r4, UnitActor_GetDirection(context->actor), 2, 0, 1);
    UnitActor_QueueAnimationWait(context->manager, context->actor, 1);
    goto end;
ac00:
    UnitActor_QueueAnimationWait(context->manager, context->actor, 1);
    UnitActor_QueueAnimation(context->manager, context->actor, 3, UnitActor_GetDirection(context->actor), 0, 0, 1);
    goto end;
special:
    r4 = ((r8 - (surfaceHeight << 12)) >> 1) + (surfaceHeight << 12);
    UnitActor_QueueAnimation(context->manager, context->actor, 5, UnitActor_GetDirection(context->actor), 4, 0, 1);
    Sound_PlayBattleEffect(0x30);
    r9 = 1;
w2:
    if (UnitActor_IsWaitingForTask(context->actor) == 0) { task->yield(r9); goto w2; }
    task->yield(0x10);
    r9 = 0;
l3:
    if (r4 < r8) {
        context->actor->worldHeight = r8 >> 12;
        r7 += 0xfae;
        r8 -= r7;
        task->yield(1);
        if (r9 > 8) { Sound_PlayBattleEffect(0x31); r9 = 0; }
        r9++;
        goto l3;
    }
    r7 -= 0xfae;
    r4 = 0xfae;
l4:
    currentHeight = r8 >> 12;
    if (surfaceHeight < currentHeight) {
        r7 -= r4;
        context->actor->worldHeight = currentHeight;
        if (r7 < r4) r7 = r4;
        r8 -= r7;
        task->yield(1);
        if (r9 > 8) { Sound_PlayBattleEffect(0x31); r9 = 0; }
        r9++;
        goto l4;
    }
    context->actor->worldHeight = surfaceHeight;
    UnitActor_QueueAnimationWait(context->manager, context->actor, 1);
    UnitActor_QueueAnimation(context->manager, context->actor, 3, UnitActor_GetDirection(context->actor), 0, 0, 1);
    r4 = 1;
w3:
    if (UnitActor_IsWaitingForTask(context->actor) == 0) { task->yield(r4); goto w3; }
end:
    if (context->callback != 0) context->callback(UnitActor_GetUnit(context->actor), context->callbackContext, task);
    context->actor->worldHeight = Map_GetMovementSurfaceHeight(context->actor->worldX, context->actor->worldZ, (void *)movementSurfaceParametersAddress);
    if (context->m < 0) {
        UnitActor_SetVisible(context->actor, 0);
        BattleVisual_QueueUnitIndicatorAtPosition(0xe, savedRenderPosition, Unit_GetProperty(UnitActor_GetUnit(context->actor), 2) & 0xff);
    }
    r4 = 1;
    w4:
        if (UnitActor_IsWaitingForTask(context->actor) == 0) { task->yield(r4); goto w4; }
    context->actor->commandHead->flags = 0;
    context->actor->commandHead = List_Remove(context->actor->commandHead, context->actor->commandHead);
    context->actor->ff4 &= ~0x80;
    Mem_Free(context);
}

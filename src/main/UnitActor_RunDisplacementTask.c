#include "types.h"
typedef struct { s32 x, y, z; } FxVector3;
extern void *UnitActor_GetUnit(void *o);
extern u32 Unit_GetBattleSlotProperty(void *o, s32 n);
extern u32 Unit_GetProperty(void *o, s32 n);
extern void UnitActor_GetTilePosition(void *o, u8 *a, u8 *b);
extern s32 Dir_FromDelta(s32 a, s32 b);
extern s32 UnitActor_GetDirection(void *o);
extern s32 UnitActor_GetRelativeDirectionAnimationFlags(s32 a, s32 b);
extern s32 Unit_GetDisplacementAnimationId(void *o);
extern s32 Unit_GetStateAnimationId(void *o);
extern void UnitActor_QueueAnimation(void *a, void *n, u32 c, u32 d, u32 e, u32 f, u32 g);
extern void UnitActor_QueueAnimationWait(void *a, void *n, s32 f);
extern void UnitActor_SetAnimationPaused(void *o, s32 v);
extern void UnitActor_SetVisible(void *o, s32 v);
extern s32 Map_AreWorldPositionsSurfaceConnected(s16 a, s16 b, s16 c, s16 d, void *t);
extern s32 Map_GetMovementSurfaceHeight(s32 x, s32 y, void *t);
extern void VEC_Subtract(FxVector3 *a, FxVector3 *b, FxVector3 *out);
extern void VEC_MultAdd(s32 t, FxVector3 *dir, FxVector3 *base, FxVector3 *out);
extern s32 FX_Div(s32 a, s32 b);
extern void UnitActor_SetColor(void *o, u32 v);
extern void UnitActor_SetAlpha(void *o, u32 v);
extern BOOL UnitActor_IsWaitingForTask(void *o);
extern void Sound_PlayBattleEffect(s32 n);
extern s32 Unit_GetDataProperty(void *o, s32 n);
extern void BattleVisual_QueueUnitValueIndicator(void *a, s32 b, s32 c, s32 d);
extern void BattleVisual_QueueUnitIndicatorAtPosition(s32 a, void *p, u32 b);
extern void Mem_Free(void *s);
extern void *List_Remove(void *a, void *b);

typedef struct { u8 p[0x12]; u16 flags; } CommandFlagsAccess;
typedef struct {
    u8 p0[0x30]; s16 x, z, y; u8 p1[6]; u16 f3c, f3e, f40; u8 p2[0xc4 - 0x42]; CommandFlagsAccess *commandHead; u8 p3[0xf4 - 0xc8]; u8 ff4;
} ActorDisplacementAccess;
typedef struct { u16 a, b, c; } H3;
typedef struct { void *manager; ActorDisplacementAccess *actor; s8 x; s8 y; s16 m; void (*callback)(void *, void *, void *); void *callbackContext; } DisplacementContext;
typedef struct { u8 p[0xc]; void (*yield)(s32); } TaskYieldAccess;

static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }

#pragma opt_lifetimes off
#pragma opt_propagation off
void UnitActor_RunDisplacementTask(TaskYieldAccess *task)
{
    s32 r4;
    DisplacementContext *context = *(DisplacementContext **)((u8 *)task + 8);
    u32 t;
    s32 r6;
    s16 bx;
    s16 bz;
    s16 rx;
    s16 ry;
    s32 r7;
    s32 r8;
    s32 r9;
    u8 startTileX, startTileY;
    u16 h[3];
    FxVector3 cur, dst, pos, dir;
    s32 z;


    context->actor->ff4 |= 0x80;
    t = Unit_GetBattleSlotProperty(UnitActor_GetUnit(context->actor), 0x45);
    UnitActor_GetTilePosition(context->actor, &startTileX, &startTileY);
    r4 = Dir_FromDelta((s8)(context->x - startTileX), (s8)(context->y - startTileY));
    r7 = UnitActor_GetRelativeDirectionAnimationFlags(r4, UnitActor_GetDirection(context->actor));
    r4 = Unit_GetDisplacementAnimationId(UnitActor_GetUnit(context->actor));
    UnitActor_QueueAnimation(context->manager, context->actor, r4, UnitActor_GetDirection(context->actor), (r7 | 0x82) & 0xff, 0, 1);
    rx = (s16)(context->x * 32 + 16);
    ry = (s16)(context->y * 32 + 16);
    bx = (s16)(startTileX * 32 + 16);
    bz = (s16)(startTileY * 32 + 16);
    r7 = Map_AreWorldPositionsSurfaceConnected(bx, bz, rx, ry, (void *)t);
    cur.x = bx << 12;
    cur.z = bz << 12;
    dst.x = rx << 12;
    dst.z = ry << 12;
    cur.y = 0;
    dst.y = 0;
    VEC_Subtract(&dst, &cur, &dir);
    r8 = 0;
    goto lc;
lb:
    VEC_MultAdd(r8, &dir, &cur, &pos);
    context->actor->x = pos.x >> 12;
    context->actor->y = pos.z >> 12;
    r6 = Map_GetMovementSurfaceHeight(context->actor->x, context->actor->y, (void *)t);
    if (r7 != 0 || r6 > context->actor->z) context->actor->z = r6;
    task->yield(1);
    r8 += 0x333;
lc:
    if (r8 <= 0x1000) goto lb;
    context->actor->x = rx;
    context->actor->y = ry;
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
        *(H3 *)h = *(H3 *)&actor->f3c;
    }
    r8 = context->actor->z << 12;
    if (context->m < 0) {
        r9 = r8 - (r6 << 12);
        Sound_PlayBattleEffect(Unit_GetDataProperty(UnitActor_GetUnit(context->actor), 0x7d));
l1:
        z = r8 >> 12;
        if (r6 < z) {
            s32 v;
            context->actor->z = z;
            r7 += 0xfae;
            r8 -= r7;
            v = FX_Div(r8 - (r6 << 12), r9);
            v = (s32)(((s64)v * 0x1f000 + 0x800) >> 12);
            if (v < 0) v = 0;
            r4 = v >> 12;
            UnitActor_SetColor(context->actor, (u16)(r4 | (r4 << 5) | (r4 << 10)));
            if (r4 < 8) r4 = 8;
            UnitActor_SetAlpha(context->actor, r4 & 0xff);
            task->yield(1);
            goto l1;
        }
        goto end;
    }
    if (context->m == 0 && *(u8 *)t == 2) goto special;
    r4 = 1;
l2:
    z = r8 >> 12;
    if (r6 < z) {
        context->actor->z = z;
        r7 += 0xfae;
        r8 -= r7;
        task->yield(r4);
        goto l2;
    }
    context->actor->z = Map_GetMovementSurfaceHeight(context->actor->x, context->actor->y, (void *)t);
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
    r4 = ((r8 - (r6 << 12)) >> 1) + (r6 << 12);
    UnitActor_QueueAnimation(context->manager, context->actor, 5, UnitActor_GetDirection(context->actor), 4, 0, 1);
    Sound_PlayBattleEffect(0x30);
    r9 = 1;
w2:
    if (UnitActor_IsWaitingForTask(context->actor) == 0) { task->yield(r9); goto w2; }
    task->yield(0x10);
    r9 = 0;
l3:
    if (r4 < r8) {
        context->actor->z = r8 >> 12;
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
    z = r8 >> 12;
    if (r6 < z) {
        r7 -= r4;
        context->actor->z = z;
        if (r7 < r4) r7 = r4;
        r8 -= r7;
        task->yield(1);
        if (r9 > 8) { Sound_PlayBattleEffect(0x31); r9 = 0; }
        r9++;
        goto l4;
    }
    context->actor->z = r6;
    UnitActor_QueueAnimationWait(context->manager, context->actor, 1);
    UnitActor_QueueAnimation(context->manager, context->actor, 3, UnitActor_GetDirection(context->actor), 0, 0, 1);
    r4 = 1;
w3:
    if (UnitActor_IsWaitingForTask(context->actor) == 0) { task->yield(r4); goto w3; }
end:
    if (context->callback != 0) context->callback(UnitActor_GetUnit(context->actor), context->callbackContext, task);
    context->actor->z = Map_GetMovementSurfaceHeight(context->actor->x, context->actor->y, (void *)t);
    if (context->m < 0) {
        UnitActor_SetVisible(context->actor, 0);
        BattleVisual_QueueUnitIndicatorAtPosition(0xe, h, Unit_GetProperty(UnitActor_GetUnit(context->actor), 2) & 0xff);
    }
    r4 = 1;
    w4:
        if (UnitActor_IsWaitingForTask(context->actor) == 0) { task->yield(r4); goto w4; }
    context->actor->commandHead->flags = 0;
    context->actor->commandHead = List_Remove(context->actor->commandHead, context->actor->commandHead);
    context->actor->ff4 &= ~0x80;
    Mem_Free(context);
}

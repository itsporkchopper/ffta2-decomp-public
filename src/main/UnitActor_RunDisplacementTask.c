#include "types.h"
typedef struct { s32 x, y, z; } V;
extern void *UnitActor_GetUnit(void *o);
extern u32 Unit_GetBattleSlotProperty(void *o, s32 n);
extern u32 Unit_GetProperty(void *o, s32 n);
extern void UnitActor_GetTilePosition(void *o, u8 *a, u8 *b);
extern s32 Dir_FromDelta(s32 a, s32 b);
extern s32 UnitActor_GetDirection(void *o);
extern s32 func_02064510(s32 a, s32 b);
extern s32 func_02062464(void *o);
extern s32 func_020623ec(void *o);
extern void UnitActor_QueueAnimation(void *a, void *n, u32 c, u32 d, u32 e, u32 f, u32 g);
extern void UnitActor_QueueAnimationWait(void *a, void *n, s32 f);
extern void UnitActor_SetAnimationPaused(void *o, s32 v);
extern void UnitActor_SetVisible(void *o, s32 v);
extern s32 func_020429d8(s16 a, s16 b, s16 c, s16 d, void *t);
extern s32 func_02042924(s32 x, s32 y, void *t);
extern void VEC_Subtract(V *a, V *b, V *out);
extern void VEC_MultAdd(s32 t, V *dir, V *base, V *out);
extern s32 FX_Div(s32 a, s32 b);
extern void UnitActor_SetColor(void *o, u32 v);
extern void UnitActor_SetAlpha(void *o, u32 v);
extern BOOL UnitActor_IsWaitingForTask(void *o);
extern void Sound_PlayBattleEffect(s32 n);
extern s32 Unit_GetDataProperty(void *o, s32 n);
extern void func_0206ee84(void *a, s32 b, s32 c, s32 d);
extern void func_0206edd0(s32 a, void *p, u32 b);
extern void Mem_Free(void *s);
extern void *List_Remove(void *a, void *b);

typedef struct { u8 p[0x12]; u16 f12; } Fc;
typedef struct {
    u8 p0[0x30]; s16 x, z, y; u8 p1[6]; u16 f3c, f3e, f40; u8 p2[0xc4 - 0x42]; Fc *fc4; u8 p3[0xf4 - 0xc8]; u8 ff4;
} Obj;
typedef struct { u16 a, b, c; } H3;
typedef struct { void *a; Obj *obj; s8 x; s8 y; s16 m; void (*fn)(void *, void *, void *); void *f10; } St;
typedef struct { u8 p[0xc]; void (*yield)(s32); } Ctx;

static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }

#pragma opt_lifetimes off
#pragma opt_propagation off
void UnitActor_RunDisplacementTask(Ctx *c)
{
    s32 r4;
    St *s = *(St **)((u8 *)c + 8);
    u32 t;
    s32 r6;
    s16 bx;
    s16 bz;
    s16 rx;
    s16 ry;
    s32 r7;
    s32 r8;
    s32 r9;
    u8 b11, b10;
    u16 h[3];
    V cur, dst, pos, dir;
    s32 z;


    s->obj->ff4 |= 0x80;
    t = Unit_GetBattleSlotProperty(UnitActor_GetUnit(s->obj), 0x45);
    UnitActor_GetTilePosition(s->obj, &b11, &b10);
    r4 = Dir_FromDelta((s8)(s->x - b11), (s8)(s->y - b10));
    r7 = func_02064510(r4, UnitActor_GetDirection(s->obj));
    r4 = func_02062464(UnitActor_GetUnit(s->obj));
    UnitActor_QueueAnimation(s->a, s->obj, r4, UnitActor_GetDirection(s->obj), (r7 | 0x82) & 0xff, 0, 1);
    rx = (s16)(s->x * 32 + 16);
    ry = (s16)(s->y * 32 + 16);
    bx = (s16)(b11 * 32 + 16);
    bz = (s16)(b10 * 32 + 16);
    r7 = func_020429d8(bx, bz, rx, ry, (void *)t);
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
    s->obj->x = pos.x >> 12;
    s->obj->y = pos.z >> 12;
    r6 = func_02042924(s->obj->x, s->obj->y, (void *)t);
    if (r7 != 0 || r6 > s->obj->z) s->obj->z = r6;
    c->yield(1);
    r8 += 0x333;
lc:
    if (r8 <= 0x1000) goto lb;
    s->obj->x = rx;
    s->obj->y = ry;
    if (r7 != 0) {
        r4 = 1;
        w1:
        if (UnitActor_IsWaitingForTask(s->obj) == 0) { c->yield(r4); goto w1; }
        UnitActor_SetAnimationPaused(s->obj, 0);
        UnitActor_QueueAnimationWait(s->a, s->obj, 1);
        goto end;
    }
    {
        Obj *o = s->obj;
        r7 = 0;
        *(H3 *)h = *(H3 *)&o->f3c;
    }
    r8 = s->obj->z << 12;
    if (s->m < 0) {
        r9 = r8 - (r6 << 12);
        Sound_PlayBattleEffect(Unit_GetDataProperty(UnitActor_GetUnit(s->obj), 0x7d));
l1:
        z = r8 >> 12;
        if (r6 < z) {
            s32 v;
            s->obj->z = z;
            r7 += 0xfae;
            r8 -= r7;
            v = FX_Div(r8 - (r6 << 12), r9);
            v = (s32)(((s64)v * 0x1f000 + 0x800) >> 12);
            if (v < 0) v = 0;
            r4 = v >> 12;
            UnitActor_SetColor(s->obj, (u16)(r4 | (r4 << 5) | (r4 << 10)));
            if (r4 < 8) r4 = 8;
            UnitActor_SetAlpha(s->obj, r4 & 0xff);
            c->yield(1);
            goto l1;
        }
        goto end;
    }
    if (s->m == 0 && *(u8 *)t == 2) goto special;
    r4 = 1;
l2:
    z = r8 >> 12;
    if (r6 < z) {
        s->obj->z = z;
        r7 += 0xfae;
        r8 -= r7;
        c->yield(r4);
        goto l2;
    }
    s->obj->z = func_02042924(s->obj->x, s->obj->y, (void *)t);
    r4 = s->m;
    if (r4 == 0 && s->fn == 0) goto ac00;
    if (s->fn == 0) func_0206ee84(UnitActor_GetUnit(s->obj), r4, 0, 0);
    UnitActor_SetAnimationPaused(s->obj, 0);
    Sound_PlayBattleEffect(0x12);
    r4 = func_020623ec(UnitActor_GetUnit(s->obj));
    UnitActor_QueueAnimation(s->a, s->obj, r4, UnitActor_GetDirection(s->obj), 2, 0, 1);
    UnitActor_QueueAnimationWait(s->a, s->obj, 1);
    goto end;
ac00:
    UnitActor_QueueAnimationWait(s->a, s->obj, 1);
    UnitActor_QueueAnimation(s->a, s->obj, 3, UnitActor_GetDirection(s->obj), 0, 0, 1);
    goto end;
special:
    r4 = ((r8 - (r6 << 12)) >> 1) + (r6 << 12);
    UnitActor_QueueAnimation(s->a, s->obj, 5, UnitActor_GetDirection(s->obj), 4, 0, 1);
    Sound_PlayBattleEffect(0x30);
    r9 = 1;
w2:
    if (UnitActor_IsWaitingForTask(s->obj) == 0) { c->yield(r9); goto w2; }
    c->yield(0x10);
    r9 = 0;
l3:
    if (r4 < r8) {
        s->obj->z = r8 >> 12;
        r7 += 0xfae;
        r8 -= r7;
        c->yield(1);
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
        s->obj->z = z;
        if (r7 < r4) r7 = r4;
        r8 -= r7;
        c->yield(1);
        if (r9 > 8) { Sound_PlayBattleEffect(0x31); r9 = 0; }
        r9++;
        goto l4;
    }
    s->obj->z = r6;
    UnitActor_QueueAnimationWait(s->a, s->obj, 1);
    UnitActor_QueueAnimation(s->a, s->obj, 3, UnitActor_GetDirection(s->obj), 0, 0, 1);
    r4 = 1;
w3:
    if (UnitActor_IsWaitingForTask(s->obj) == 0) { c->yield(r4); goto w3; }
end:
    if (s->fn != 0) s->fn(UnitActor_GetUnit(s->obj), s->f10, c);
    s->obj->z = func_02042924(s->obj->x, s->obj->y, (void *)t);
    if (s->m < 0) {
        UnitActor_SetVisible(s->obj, 0);
        func_0206edd0(0xe, h, Unit_GetProperty(UnitActor_GetUnit(s->obj), 2) & 0xff);
    }
    r4 = 1;
    w4:
        if (UnitActor_IsWaitingForTask(s->obj) == 0) { c->yield(r4); goto w4; }
    s->obj->fc4->f12 = 0;
    s->obj->fc4 = List_Remove(s->obj->fc4, s->obj->fc4);
    s->obj->ff4 &= ~0x80;
    Mem_Free(s);
}

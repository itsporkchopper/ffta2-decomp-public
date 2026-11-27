#include "types.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_propagation off


typedef struct E { u8 b0, b1, b2, b3; } E;

typedef struct T {
    struct T *next;
    u8 p4[0x2c];
    s16 s30;
    u8 p32[2];
    s16 s34;
    u8 p36[0x3e];
    void *f74;
    u8 p78[0x62];
    u16 flags;
    s8 dx;
    s8 dy;
    s16 sx;
    s16 sy;
} T;

typedef struct R {
    u8 p0[0x30];
    s16 s30;
    u8 p32[2];
    s16 s34;
    u8 p36[0x4a];
    u16 h80;
    u8 p82[6];
    E *f88;
} R;

extern void UnitActor_GetTilePosition(T *t, u8 *x, u8 *y);
extern void UnitActor_CalculateAvoidanceOffsetDirection(s32 a, s32 b, s32 c, s32 d, s8 *e, s8 *f);
extern s32 abs(s32 v);

s32 UnitActorManager_UpdateMovementAvoidanceOffsets(u8 *self, R *r, s32 res, T *t)
{
    E *cur;
    s32 v;
    E *prv;
    u8 xy[2];
    E *nxt;
    s32 h;
    s32 a;

    res = 1;
    cur = &r->f88[r->h80];
    if (cur->b1 != 0xff) nxt = &r->f88[r->h80 + 1];
    else nxt = cur;
    prv = r->h80 != 0 ? &r->f88[r->h80 - 1] : cur;

    if (cur->b1 != 0x30 && cur->b1 != 0x31 && cur->b1 != 0x32 &&
        cur->b1 != 0x10 && cur->b1 != 0x11 && cur->b1 != 0x12) goto go;
    return 1;
go:
    t = *(T **)(self + 0x25a0);
    goto cond;
body:
    {
        if (t == (T *)r || t->f74 == 0) goto next;
        UnitActor_GetTilePosition(t, &xy[1], &xy[0]);
        if (cur->b2 == xy[1] && cur->b3 == xy[0]) {
            if (!(t->flags & 0x20)) {
                UnitActor_CalculateAvoidanceOffsetDirection(cur->b0, nxt->b0, prv->b2, prv->b3, &t->dx, &t->dy);
                t->flags |= 0x20;
                t->sx = t->s30;
                t->sy = t->s34;
            }
            a = abs(cur->b2 * 32 + 16 - r->s30);
            v = a + abs(cur->b3 * 32 + 16 - r->s34);
            v = 0x1e - v;
            if (v < 0) v = 0;
            if (v > 0x1e) v = 0x1e;
            h = v >> 1;
            res = 0;
            t->s30 = t->sx + t->dx * h;
            t->s34 = t->sy + t->dy * h;
        } else if (t->flags & 0x20) {
            res = 0;
            a = abs(xy[1] * 32 + 16 - r->s30);
            v = a + abs(xy[0] * 32 + 16 - r->s34);
            v = 0x1e - v;
            if (v < 0) v = 0;
            if (v > 0x1e) v = 0x1e;
            h = v >> 1;
            t->s30 = t->sx + t->dx * h;
            t->s34 = t->sy + t->dy * h;
            if (h == 0) {
                t->flags &= ~0x20;
                res = 1;
            }
        }
    }
next:
    t = t->next;
cond:
    if (t != 0) goto body;
    return res;
}

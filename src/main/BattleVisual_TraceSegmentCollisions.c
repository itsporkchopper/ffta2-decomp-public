#include "types.h"

typedef struct { s32 x, y, z; } V;

extern void VEC_Subtract(V *a, V *b, V *r);
extern s32 VEC_Mag(V *v);
extern s32 FX_Div(s32 a, s32 b);
extern void VEC_MultAdd(s32 k, V *a, V *b, V *r);
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_FindUnitAtTile(void *a, s32 x, s32 z);
extern s32 Unit_PassesObserverHiddenStateFilter(s32 a, s32 b);
extern u32 Unit_GetBattleSlotProperty(s32 w, s32 id);
extern s32 Unit_GetFootprintTiles(u8 *buf, s32 w, u32 a, u32 b);
extern s32 Unit_UsesThreeByTwoFootprint(s32 w);
extern s32 Unit_UsesThreeByThreeFootprint(s32 w);
extern u32 Unit_GetProperty(s32 w, s32 id);
extern s32 Map_GetTileSurfaceWorldPosition(s16 *a, s16 *b, s16 *c, u32 d, u32 e);
extern s16 Map_GetSurfaceHeightAtWorldPosition(s32 a, s32 b);
extern s32 VEC_Distance(V *a, V *b);
extern void Rect_Union(s32 *o, s32 *a, s32 *b);
extern s32 Unit_TestFlagSafe(s32 w, s32 id);

static inline BOOL fl20(s32 w)
{
    return (Unit_GetProperty(w, 8) & 0x20) != 0;
}

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
s32 BattleVisual_TraceSegmentCollisions(s32 a, s32 b, V *c, V *d, V *e, s32 *f, s32 *g, s32 h)
{
    V P;
    V V1;
    V R;
    V T;
    u8 buf[20];
    s32 Q[4];
    s32 Q2[4];
    s16 sa[3];
    s16 sb[3];
    s32 step;
    s32 lim;
    u8 k18;
    u8 k14;
    s32 t;
    s32 bound;
    s32 w;
    s32 n;
    u8 x;
    u8 z;
    s32 i;
    s32 dist;

    VEC_Subtract(d, c, &V1);
    n = FX_Div(VEC_Mag(&V1), 0x4000);
    if (n == 0) {
        step = 0x1000;
    } else {
        step = FX_Div(0x1000, n);
        if (step == 0) step = 1;
    }
    k18 = 0xff;
    k14 = 0xff;
    w = 0;
    n = 0;
    t = 0;
loop:
    if (t > 0x1000) t = 0x1000;
    VEC_MultAdd(t, &V1, c, &P);
    x = ((P.x >> 12) / 32) & 0xff;
    z = ((P.z >> 12) / 32) & 0xff;
    if (k18 == x && k14 == z) goto after;
    w = UnitActor_FindUnitAtTile(Battle_GetContext() + 0x1b8 + 0x9c00, x, z);
    if (w == a) w = 0;
    if (w != 0) {
        if (Unit_PassesObserverHiddenStateFilter(a, w) == 0) w = 0;
    }
    k18 = x;
    k14 = z;
    n = 0;
    if (w == 0) goto after;
    {
        u32 q1, q2;
        q1 = Unit_GetBattleSlotProperty(w, 0x2e);
        q2 = Unit_GetBattleSlotProperty(w, 0x2f);
        n = Unit_GetFootprintTiles(buf, w, q1 & 0xff, q2 & 0xff);
    }
    if (Unit_UsesThreeByTwoFootprint(w) != 0) {
        bound = 0x80000;
    } else if (Unit_UsesThreeByThreeFootprint(w) != 0) {
        bound = 0x80000;
        lim = 0x2c000;
    } else if (fl20(w)) {
        bound = 0x20000;
        lim = 0x10000;
    } else {
        bound = 0x30000;
        lim = 0xe000;
    }
    {
        u32 q1, q2;
        q1 = Unit_GetBattleSlotProperty(w, 0x2e);
        q2 = Unit_GetBattleSlotProperty(w, 0x2f);
        Map_GetTileSurfaceWorldPosition(&sa[2], &sa[1], &sa[0], q1 & 0xff, q2 & 0xff);
    }
    bound += sa[1] << 12;
    R.x = sa[2] << 12;
    R.z = sa[0] << 12;
    R.y = 0;
after:
    dist = Map_GetSurfaceHeightAtWorldPosition((s16)(P.x >> 12), (s16)(P.z >> 12));
    if (P.y <= dist << 12) {
        *f = 0;
        *e = P;
        return t;
    }
    if (*g == 0) {
        if ((dist << 12) + 0x10000 > P.y) *g = 1;
    }
    if (n <= 1 || n >= 9) {
        if (w != 0 && bound > P.y) {
            T = P;
            T.y = 0;
            if (VEC_Distance(&T, &R) >= lim) goto next;
            *f = w;
            if (fl20(w)) *f = 0;
            if (h != 0) {
                if (Unit_TestFlagSafe(w, 2) != 0) *f = 0;
            }
            *e = P;
            return t;
        }
        if (*g != 0) goto next;
        if (w == 0 || w == b) goto next;
        if (bound + 0x10000 <= P.y) goto next;
        T = P;
        T.y = 0;
        if (VEC_Distance(&T, &R) < lim + 0x4000) *g = 1;
        goto next;
    }
    Map_GetTileSurfaceWorldPosition(&sb[2], &sb[1], &sb[0], buf[0], buf[1]);
    Q[1] = sb[2];
    Q[0] = sb[2];
    Q[3] = sb[0];
    Q[2] = sb[0];
    i = 1;
    goto c1;
b1:
    Map_GetTileSurfaceWorldPosition(&sb[2], &sb[1], &sb[0], buf[i * 2], ((u8 (*)[2])(buf + 1))[i][0]);
    Q2[1] = sb[2];
    Q2[0] = sb[2];
    Q2[3] = sb[0];
    Q2[2] = sb[0];
    Rect_Union(Q, Q, Q2);
    i++;
c1:
    if (i < n) goto b1;
    Q[0] -= 0x10;
    Q[1] += 0x10;
    Q[2] -= 0x10;
    Q[3] += 0x10;
    if (Q[0] >= P.x >> 12) goto next;
    if (Q[1] <= P.x >> 12) goto next;
    if (Q[2] >= P.z >> 12) goto next;
    if (Q[3] <= P.z >> 12) goto next;
    i = 1;
    goto c2;
b2:
    Map_GetTileSurfaceWorldPosition(&sb[2], &sb[1], &sb[0], buf[i * 2], ((u8 (*)[2])(buf + 1))[i][0]);
    i++;
c2:
    if (i < n) goto b2;
    if (bound > P.y) {
        *f = w;
        if (fl20(w)) *f = 0;
        if (h != 0) {
            if (Unit_TestFlagSafe(w, 2) != 0) *f = 0;
        }
        *e = P;
        return t;
    }
    if (*g == 0) {
        if (w != 0 && w != b && bound + 0x10000 > P.y) *g = 1;
    }
next:
    if (t < 0x1000) {
        t += step;
        goto loop;
    }
    *f = b;
    if (fl20(b)) *f = 0;
    if (h != 0) {
        if (Unit_TestFlagSafe(b, 2) != 0) *f = 0;
    }
    *e = *d;
    return 0x1000;
}

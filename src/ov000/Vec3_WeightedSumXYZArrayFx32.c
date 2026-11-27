#include "types.h"

typedef struct { s32 x, y, z, w; } V4;

static inline s32 fxm(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}

#pragma opt_loop_invariants off
void Vec3_WeightedSumXYZArrayFx32(V4 *o, V4 *a, V4 *b, s32 s, s32 t, s32 n)
{
    unsigned long z;
    s32 i;
    u32 u;
    s32 v;
    i = 0;
    goto cond;
body:
    u = fxm(b[i].x, t);
    v = fxm(a[i].x, s);
    o[i].x = v + u;
    u = fxm(b[i].y, t);
    v = fxm(a[i].y, s);
    o[i].y = v + u;
    u = fxm(b[i].z, t);
    z = fxm(a[i].z, s);
    u = z + u;
    o[i].z = u;
    i++;
cond:
    if (i < n) goto body;
}

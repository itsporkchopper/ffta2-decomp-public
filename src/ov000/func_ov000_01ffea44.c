#include "types.h"

typedef struct { s32 x, y, z, w; } V4;

static inline s32 fxm(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_loop_invariants off
void func_ov000_01ffea44(V4 *o, V4 *a, V4 *b, s32 s, s32 t, s32 n)
{
    s32 i;
    s32 u;
    i = 0;
    goto cond;
body:
    u = fxm(b[i].x, t);
    o[i].x = u + fxm(a[i].x, s);
    u = fxm(b[i].y, t);
    o[i].y = u + fxm(a[i].y, s);
    u = fxm(b[i].z, t);
    o[i].z = u + fxm(a[i].z, s);
    i++;
cond:
    if (i < n) goto body;
}

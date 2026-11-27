#include "types.h"

typedef struct { u8 b[12]; } P;
extern s32 BattleVisual_TraceSegmentCollisions(s32 a, s32 b, void *c, void *d, s32 e, s32 *f, s32 *g, s32 h);

#pragma opt_strength_reduction off
s32 BattleVisual_TracePolylineCollisions(s32 a, s32 b, P *arr, s32 n, s32 e, s32 *f, s32 *g, s32 h)
{
    s32 i;
    s32 r;

    *g = 0;
    *f = 0;
    i = 1;
    goto cond;
body:
    r = BattleVisual_TraceSegmentCollisions(a, b, &arr[i - 1], &arr[i], e, f, g, h);
    if (r != 0x1000) return r + ((i - 1) << 12);
    i++;
cond:
    if (i < n) goto body;
    return (n - 1) << 12;
}

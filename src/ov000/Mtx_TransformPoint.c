#include "types.h"

typedef struct { s32 x, y, z, w; } V4;

#define fxm(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))

extern s32 data_027e1338[];
extern s32 gCurrentTransformMatrix[];
extern s32 data_027e1348[];
extern s32 data_027e1358[];

#pragma opt_propagation off
#pragma opt_loop_invariants off
void Mtx_TransformPoint(V4 *src, s32 *out)
{
    s32 i;
    V4 l;
    s32 tx, ty, tz;
    l = *src;
    i = 0;
    goto cond;
body:
    ty = fxm(data_027e1338[i], l.y + (i - i));
    tx = fxm(gCurrentTransformMatrix[i], l.x + (i - i));
    tz = fxm(data_027e1348[i], l.z + (i - i));
    out[i] = data_027e1358[i] + (tz + (tx + ty));
    i++;
cond:
    if (i < 3) goto body;
}

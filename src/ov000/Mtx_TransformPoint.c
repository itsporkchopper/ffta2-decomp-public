#include "types.h"

typedef struct { s32 x, y, z, w; } V4;

#define fxm(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))

extern s32 gCurrentTransformYRow[];
extern s32 gCurrentTransformMatrix[];
extern s32 gCurrentTransformZRow[];
extern s32 gCurrentTransformTranslationRow[];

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
    ty = fxm(gCurrentTransformYRow[i], l.y + (i - i));
    tx = fxm(gCurrentTransformMatrix[i], l.x + (i - i));
    tz = fxm(gCurrentTransformZRow[i], l.z + (i - i));
    out[i] = gCurrentTransformTranslationRow[i] + (tz + (tx + ty));
    i++;
cond:
    if (i < 3) goto body;
}

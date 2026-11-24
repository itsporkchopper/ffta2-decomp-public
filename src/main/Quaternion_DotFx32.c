#include "types.h"
#pragma opt_propagation off
typedef struct { s32 a, b, c, d; } V4;
#define FM(x, y) ((s32)(((s64)(x) * (y) + 0x800) >> 12))
s32 Quaternion_DotFx32(V4 *p, V4 *q) {
    s32 ty = FM(p->b, q->b);
    s32 tx = FM(p->a, q->a);
    s32 tz = FM(p->c, q->c);
    s32 tw = FM(p->d, q->d);
    return tw + (tz + (tx + ty));
}

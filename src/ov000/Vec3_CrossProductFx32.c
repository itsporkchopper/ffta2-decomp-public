#include "types.h"

typedef struct { s32 x, y, z; } V3;

#define fxm(a, b) ((s32)(((s64)(a) * (b) + 0x800LL) >> 12))

void Vec3_CrossProductFx32(V3 *a, V3 *b, V3 *o)
{
    s32 t;
    t = fxm(b->y, a->z);
    t = fxm(a->y, b->z) - t;
    o->x = t;
    t = fxm(b->z, a->x);
    t = fxm(a->z, b->x) - t;
    o->y = t;
    t = fxm(b->x, a->y);
    t = fxm(a->x, b->y) - t;
    o->z = t;
}

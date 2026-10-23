#include "types.h"

typedef struct { s32 x, y, z; } V3;

static inline s32 fxm(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}

void func_ov000_01ffe0d8(V3 *a, V3 *b, V3 *o)
{
    o->x = fxm(a->y, b->z) - fxm(a->z, b->y);
    o->y = fxm(a->z, b->x) - fxm(a->x, b->z);
    o->z = fxm(a->x, b->y) - fxm(a->y, b->x);
}

#include "types.h"

typedef struct { s32 x, y, z; } V;

void func_020030c8(s32 k, V *a, V *b, V *r)
{
    r->x = b->x + (s32)(((s64)k * a->x) >> 12);
    r->y = b->y + (s32)(((s64)k * a->y) >> 12);
    r->z = b->z + (s32)(((s64)k * a->z) >> 12);
}

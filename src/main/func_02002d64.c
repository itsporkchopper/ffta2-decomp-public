#include "types.h"

typedef struct { s32 x, y, z; } V;

s32 func_02002d64(V *a, V *b)
{
    s64 s = (s64)a->y * b->y;
    s += (s64)a->x * b->x;
    s += (s64)a->z * b->z;
    return (s32)((s + 0x800) >> 12);
}

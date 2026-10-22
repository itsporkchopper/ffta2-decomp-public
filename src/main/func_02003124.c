#include "types.h"
typedef struct { s32 x, y, z; } V;
s32 func_02003124(V *a, V *b)
{
    s32 dx = a->x - b->x; s32 dy = a->y - b->y; s32 dz = a->z - b->z;
    s64 s = (s64)dx * dx;
    s += (s64)dy * dy;
    s += (s64)dz * dz;
    *(volatile u16 *)0x040002b0 = 1;
    *(volatile u64 *)0x040002b8 = (u64)s << 2;
    while (*(volatile u16 *)0x040002b0 & 0x8000) {
    }
    return ((s32)*(volatile u32 *)0x040002b4 + 1) >> 1;
}

#include "types.h"

typedef struct { s32 x, y, z; } V;

s32 func_02002e24(V *v)
{
    s64 s = (s64)v->y * v->y;
    s += (s64)v->x * v->x;
    s += (s64)v->z * v->z;
    *(volatile u16 *)0x040002b0 = 1;
    *(volatile u64 *)0x040002b8 = (u64)s << 2;
    while (*(volatile u16 *)0x040002b0 & 0x8000) {
    }
    return (s32)((*(volatile u32 *)0x040002b4 + 1) >> 1);
}

#include "types.h"

typedef struct { s32 x, y, z; } VecFx32;

void VEC_Normalize(VecFx32 *src, VecFx32 *out)
{
    s64 squaredLength = (s64)src->x * src->x;
    s64 q, t;
    s32 doubledLength;
    squaredLength += (s64)src->y * src->y;
    squaredLength += (s64)src->z * src->z;
    *(volatile u16 *)0x04000280 = 2;
    *(volatile u64 *)0x04000290 = (u64)0x1000000 << 32;
    *(volatile u64 *)0x04000298 = (u64)squaredLength;
    *(volatile u16 *)0x040002b0 = 1;
    *(u64 *)0x040002b8 = (u64)squaredLength << 2;
    while (*(volatile u16 *)0x040002b0 & 0x8000) {
    }
    doubledLength = *(volatile s32 *)0x040002b4;
    while (*(volatile u16 *)0x04000280 & 0x8000) {
    }
    q = *(s64 *)0x040002a0;
    t = q * doubledLength;
    out->x = (s32)((t * src->x + ((s64)0x1000 << 32)) >> 45);
    out->y = (s32)((t * src->y + ((s64)0x1000 << 32)) >> 45);
    out->z = (s32)((t * src->z + ((s64)0x1000 << 32)) >> 45);
}

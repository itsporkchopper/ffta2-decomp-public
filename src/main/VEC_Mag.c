#include "types.h"
typedef struct { s32 x, y, z; } VecFx32;
s32 VEC_Mag(VecFx32 *vector)
{
    s64 squaredMagnitude = (s64)vector->x * vector->x;
    squaredMagnitude += (s64)vector->y * vector->y;
    squaredMagnitude += (s64)vector->z * vector->z;
    *(volatile u16 *)0x040002b0 = 1;
    *(volatile u64 *)0x040002b8 = (u64)squaredMagnitude << 2;
    while (*(volatile u16 *)0x040002b0 & 0x8000) {
    }
    return ((s32)*(volatile u32 *)0x040002b4 + 1) >> 1;
}

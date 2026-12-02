#include "types.h"
typedef struct { s32 x, y, z; } VecFx32;
s32 VEC_Distance(VecFx32 *firstVector, VecFx32 *secondVector)
{
    s32 dx = firstVector->x - secondVector->x; s32 dy = firstVector->y - secondVector->y; s32 dz = firstVector->z - secondVector->z;
    s64 squaredDistance = (s64)dx * dx;
    squaredDistance += (s64)dy * dy;
    squaredDistance += (s64)dz * dz;
    *(volatile u16 *)0x040002b0 = 1;
    *(volatile u64 *)0x040002b8 = (u64)squaredDistance << 2;
    while (*(volatile u16 *)0x040002b0 & 0x8000) {
    }
    return ((s32)*(volatile u32 *)0x040002b4 + 1) >> 1;
}

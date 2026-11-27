#include "types.h"

extern u32 Unit_GetProperty(u32 a, u32 b);

s32 UnitSort_CompareCurrentPrimaryResourceDescending(u32 *a, u32 *b)
{
    u32 y = *b;
    u32 x = Unit_GetProperty(*a, 0x1d);
    u32 z = Unit_GetProperty(y, 0x1d);
    if (x > z) return -1;
    if (x < z) return 1;
    return 0;
}

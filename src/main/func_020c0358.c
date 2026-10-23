#include "types.h"

extern u32 func_020b4e18(u32 a, u32 b);

s32 func_020c0358(u32 *a, u32 *b)
{
    u32 y = *b;
    u32 x = func_020b4e18(*a, 0x1d);
    u32 z = func_020b4e18(y, 0x1d);
    if (x > z) return -1;
    if (x < z) return 1;
    return 0;
}

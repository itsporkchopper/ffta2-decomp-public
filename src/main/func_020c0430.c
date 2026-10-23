#include "types.h"
s32 func_020c0430(u32 *a, u32 *b)
{
    u32 y = b[1];
    u32 x = a[1];
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

#include "types.h"
#pragma opt_strength_reduction off
s32 Array_ContainsS32(s32 *values, s32 n, s32 value)
{
    s32 i;
    i = 0;
    goto cond;
body:
    if (value == values[i]) return 1;
    i++;
cond:
    if (i < n) goto body;
    return 0;
}

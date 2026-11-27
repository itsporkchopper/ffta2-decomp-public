#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
s32 Array_ContainsBytePair(u8 *p, s32 n, u32 a, u32 b)
{
    s32 i = 0;
    s32 k;
    goto cond;
body:
    k = i << 1;
    if (a == p[i * 2] && b == *(p + k + 1)) return 1;
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
#pragma opt_strength_reduction reset

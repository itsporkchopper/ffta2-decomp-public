#include "types.h"
#pragma opt_strength_reduction off
s32 func_020c09ac(u8 *p, s32 n, u32 a, u32 b)
{
    s32 i = 0;
    goto cond;
body:
    if (a == p[i * 2] && b == p[i * 2 + 1]) return 1;
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
#pragma opt_strength_reduction reset

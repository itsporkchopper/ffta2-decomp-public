#include "types.h"
#pragma opt_strength_reduction off

s32 Array_ContainsS16(s16 *p, s32 n, s32 searchValue)
{
    s32 i = 0;
    goto cond;
body:
    if (searchValue == p[i]) return 1;
    i++;
cond:
    if (i < n) goto body;
    return 0;
}

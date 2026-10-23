#include "types.h"
#pragma opt_strength_reduction off
s32 func_02072774(s32 *a, s32 n, s32 v)
{
    s32 i;
    i = 0;
    goto cond;
body:
    if (v == a[i]) return 1;
    i++;
cond:
    if (i < n) goto body;
    return 0;
}

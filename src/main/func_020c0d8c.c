#include "types.h"
extern u16 *func_020c0d74(u32 o);
#pragma opt_strength_reduction off
s32 func_020c0d8c(u32 o, u32 v)
{
    u16 *t = func_020c0d74(o);
    volatile u16 *lim;
    s32 i;
    i = 0;
    lim = t + 0x400;
    goto cond;
body:
    if (v == t[i]) return 1;
    i++;
cond:
    if (i < *lim) goto body;
    return 0;
}
#pragma opt_strength_reduction reset

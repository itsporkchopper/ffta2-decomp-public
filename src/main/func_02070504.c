#include "types.h"
#pragma opt_strength_reduction off
BOOL func_02070504(u8 *p)
{
    u32 i = 0;
    goto cond;
body:
    if (*(u32 *)(p + i * 4 + 0x10) != 0) return 1;
    i++;
cond:
    if (i < 3) goto body;
    return 0;
}
#pragma opt_strength_reduction reset

#include "types.h"

extern u8 data_0212eb18[];

#pragma opt_strength_reduction off
void func_020882c4(void)
{
    s32 i = 0;
    goto cond;
body:
    data_0212eb18[i] = 1;
    i++;
cond:
    if (i < 4) goto body;
}

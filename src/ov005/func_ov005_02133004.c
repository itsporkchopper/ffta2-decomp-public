#include "types.h"

extern u8 *gAuctionSub;

#pragma opt_strength_reduction off
void func_ov005_02133004(void)
{
    int i = 0;
    goto cond;
body:
    *(gAuctionSub + i * 10 + 0x1b0) = 0;
    i++;
cond:
    if (i < 0x30) goto body;
}
#pragma opt_strength_reduction reset

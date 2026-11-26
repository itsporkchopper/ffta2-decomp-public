#include "types.h"

extern u8 *gAuctionSub;

#pragma opt_strength_reduction off
void AuctionSub_DeactivateMatchingSprites(s32 a)
{
    int i = 0;
    u8 z = 0;
    goto cond;
body:
    {
        u8 *e = (u8 *)(i * 10) + (u32)gAuctionSub;
        i++;
        if (a == *(s16 *)(e + 0x1b8)) {
            *(e + 0x1b0) = z;
        }
    }
cond:
    if (i < 0x30) goto body;
}
#pragma opt_strength_reduction reset

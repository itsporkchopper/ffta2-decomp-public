#include "types.h"

extern u8 *gAuctionSub;

#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
u8 *AuctionSub_FindInactiveSpriteEntry(void)
{
    int i;
    i = 0;
    goto cond;
body:
    if (*(s8 *)(gAuctionSub + 0x1b0 + i * 10) == 0) {
        return gAuctionSub + 0x1b0 + i * 10;
    }
    i++;
cond:
    if (i < 0x30) goto body;
    return 0;
}

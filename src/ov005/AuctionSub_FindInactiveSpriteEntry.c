#include "auction_sub_state.h"

extern AuctionSubState *gAuctionSub;

#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
AuctionSubSpriteEntry *AuctionSub_FindInactiveSpriteEntry(void)
{
    int i;
    i = 0;
    goto cond;
body:
    if (gAuctionSub->spriteEntries[i].active == 0) {
        return &gAuctionSub->spriteEntries[i];
    }
    i++;
cond:
    if (i < 0x30) goto body;
    return 0;
}

#include "auction_sub_state.h"

extern AuctionSubState *gAuctionSub;

#pragma opt_strength_reduction off
void AuctionSub_ClearSpriteActiveFlags(void)
{
    int i = 0;
    goto cond;
body:
    gAuctionSub->spriteEntries[i].active = 0;
    i++;
cond:
    if (i < 0x30) goto body;
}
#pragma opt_strength_reduction reset

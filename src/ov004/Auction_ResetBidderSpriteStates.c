#include "auction_state.h"
#pragma opt_propagation off

extern AuctionControl gAuction;
extern int Auction_GetBidderListCount(void);


#pragma opt_strength_reduction off
void Auction_ResetBidderSpriteStates(void)
{
    int i = 0;
    AuctionBidderSpriteState *spriteStates = gAuction.runtime->spriteStates;
    goto cond;
body:
    spriteStates[i].contextHandle = 0;
    spriteStates[i].currentAnimationId = 0;
    spriteStates[i].requestedAnimationId = 0;
    spriteStates[i].currentValue = 0;
    spriteStates[i].previousValue = 0;
    i++;
cond:
    if (i < Auction_GetBidderListCount()) goto body;
}

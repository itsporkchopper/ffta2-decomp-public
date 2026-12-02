#include "auction_state.h"

extern AuctionControl gAuction;

extern int Auction_GetBidderListCount(void);

#pragma opt_strength_reduction off
void Auction_UpdateBidderAnimationRequests(void)
{
    int i = 0;
    goto cond;
body:
    {
        AuctionBidderSpriteState *spriteState = gAuction.runtime->spriteStates + i;
        spriteState->requestedAnimationId = 0;
        if (spriteState->currentValue == 0) {
            spriteState->requestedAnimationId = 0x19;
        } else if (spriteState->currentValue < spriteState->previousValue) {
            spriteState->requestedAnimationId = 0x19;
        }
        i++;
        if (spriteState->currentValue > spriteState->previousValue) spriteState->requestedAnimationId = 4;
        spriteState->previousValue = spriteState->currentValue;
    }
cond:
    if (i < Auction_GetBidderListCount()) goto body;
}

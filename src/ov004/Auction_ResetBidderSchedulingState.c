#include "auction_state.h"

extern AuctionControl gAuction;

#pragma opt_strength_reduction off
void Auction_ResetBidderSchedulingState(void)
{
    int i = 0;
    int z = i;
    goto cond;
body:
    gAuction.runtime->bidderState[i] = z;
    gAuction.runtime->rankEffectPending[i] = z;
    gAuction.runtime->queuedBidderState[i] = z;
    gAuction.runtime->bidderChancePercent[i] = z;
    gAuction.runtime->countdownReload[i] = z;
    gAuction.runtime->countdown[i] = z;
    i++;
cond:
    if (i < 6) goto body;
}

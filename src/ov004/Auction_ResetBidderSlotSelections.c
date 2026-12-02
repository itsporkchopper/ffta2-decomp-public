#include "auction_state.h"

extern AuctionControl gAuction;

void Auction_ResetBidderSlotSelections(void)
{
    s32 i = 0;
    s32 noSlotIndex = 4;
    goto cond;
body:
    gAuction.runtime->bidderSelectedSlots[i] = noSlotIndex;
    i++;
cond:
    if (i < 6) goto body;
}

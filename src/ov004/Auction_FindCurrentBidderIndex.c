#include "auction_state.h"

extern AuctionControl gAuction;
typedef struct { u8 pad[0x118]; } E;

#pragma opt_strength_reduction off
s32 Auction_FindCurrentBidderIndex(void)
{
    AuctionRuntime *auctionState = gAuction.runtime;
    s32 i = 0;
    goto cond;
body:
    if (auctionState->currentBidderId == *(s8 *)((u8 *)&((E *)auctionState)[i] + 0x127)) return i;
    i++;
cond:
    if (i < 6) goto body;
    return i;
}
#pragma opt_strength_reduction reset

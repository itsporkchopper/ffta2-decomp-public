#include "auction_state.h"

extern AuctionControl gAuction;
typedef struct { u8 pad[0x118]; } BidderEntryView;

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
s32 Auction_FindBidderIndex(s32 bidderId)
{
    u8 *auctionState;
    s32 bidderIndex = 0;
    goto cond;
body:
    auctionState = ((u8 *)gAuction.runtime);
    if (bidderId == *(s8 *)((u8 *)&((BidderEntryView *)auctionState)[bidderIndex] + 0x127)) goto out;
    bidderIndex++;
cond:
    if (bidderIndex < 6) goto body;
out:
    return bidderIndex;
}
#pragma opt_strength_reduction reset

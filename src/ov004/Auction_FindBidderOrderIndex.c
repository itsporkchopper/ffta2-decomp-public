#include "auction_state.h"

extern AuctionControl gAuction;
extern int Auction_GetBidderListCount(void);

#pragma opt_strength_reduction off
int Auction_FindBidderOrderIndex(int bidderId)
{
    int i = 0;
    goto cond;
body:
    if (bidderId == *(s8 *)(((u8 *)gAuction.runtime) + i * 8 + 0x924)) goto done;
    i++;
cond:
    if (i < Auction_GetBidderListCount()) goto body;
done:
    return i;
}

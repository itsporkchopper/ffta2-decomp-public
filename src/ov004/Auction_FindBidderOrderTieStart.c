#include "auction_state.h"
#pragma opt_common_subs off

extern AuctionControl gAuction;
extern int Auction_GetBidderListCount(void);

#pragma opt_strength_reduction off
int Auction_FindBidderOrderTieStart(int bidderId)
{
    int tieStartIndex = 0;
    int previousSortValue;
    int i = 0;
    u8 *auctionState;
    previousSortValue = *(s32 *)(((u8 *)gAuction.runtime) + 0x928);
    goto cond;
body:
    auctionState = ((u8 *)gAuction.runtime);
    {
        int sortValue = *(s32 *)(auctionState + i * 8 + 0x928);
        if (previousSortValue != sortValue) {
            previousSortValue = sortValue;
            tieStartIndex = i;
        }
        if (bidderId == *(s8 *)(auctionState + i * 8 + 0x900 + 0x24)) return tieStartIndex;
    }
    i++;
cond:
    if (i < Auction_GetBidderListCount()) goto body;
    return -1;
}

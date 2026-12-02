#include "auction_state.h"

extern AuctionControl gAuction;
extern int Auction_GetBidderListCount(void);

#pragma opt_strength_reduction off
void Auction_ApplyPendingBidderCountTransfers(void)
{
    int i = 0;
    int z = i;
    int j = i;
    goto c1;
b1:
    {
        u8 *bidderEntry = (u8 *)&gAuction.runtime->bidders[i];
        j = 0;
        goto c2;
b2:
        {
            u8 *motionNode = bidderEntry + j * 16;
            if (*(s8 *)(motionNode + 0x18) != 0) {
                *(s8 *)(motionNode + 0x18) = z;
                *(s8 *)(bidderEntry + 0x12) = *(s8 *)(bidderEntry + 0x12) + 1;
            }
        }
        j++;
c2:
        if (j < 16) goto b2;
    }
    i++;
c1:
    if (i < Auction_GetBidderListCount()) goto b1;
}

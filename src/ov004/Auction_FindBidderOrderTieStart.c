#include "types.h"
#pragma opt_common_subs off

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
extern int Auction_GetBidderListCount(void);

#pragma opt_strength_reduction off
int Auction_FindBidderOrderTieStart(int bidderId)
{
    int tieStartIndex = 0;
    int last;
    int i = 0;
    u8 *auctionState;
    last = *(s32 *)(gAuction.p + 0x928);
    goto cond;
body:
    auctionState = gAuction.p;
    {
        int cur = *(s32 *)(auctionState + i * 8 + 0x928);
        if (last != cur) {
            last = cur;
            tieStartIndex = i;
        }
        if (bidderId == *(s8 *)(auctionState + i * 8 + 0x900 + 0x24)) return tieStartIndex;
    }
    i++;
cond:
    if (i < Auction_GetBidderListCount()) goto body;
    return -1;
}

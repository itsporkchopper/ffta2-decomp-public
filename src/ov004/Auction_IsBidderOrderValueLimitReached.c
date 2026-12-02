#include "auction_state.h"
#pragma opt_strength_reduction off

typedef struct {
    u8 pad0[0x12];
    s8 settledCount;
    u8 pad13;
    u8 arr14[4];
    struct {
        s8 active;
        u8 pad[3];
        s32 b;
        s32 c;
        s32 d;
    } motionNodes[16];
} AuctionBidderOrderValueView;

extern AuctionControl gAuction;
extern s32 Auction_GetBidderListCount(void);

s32 Auction_IsBidderOrderValueLimitReached(void)
{
    s32 i = 0;
    goto c;
b:
    {
        s32 j, orderValue;
        AuctionBidderOrderValueView *bidderEntry;
        bidderEntry = (AuctionBidderOrderValueView *)((u8 *)&gAuction.runtime->bidders[i]);
        j = 0;
        orderValue = bidderEntry->settledCount;
        goto c2;
b2:
        if (bidderEntry->motionNodes[j].active != 0) orderValue++;
        j++;
c2:
        if (j < 16) goto b2;
        if (orderValue >= 30) return 1;
        i++;
    }
c:
    if (i < Auction_GetBidderListCount()) goto b;
    return 0;
}

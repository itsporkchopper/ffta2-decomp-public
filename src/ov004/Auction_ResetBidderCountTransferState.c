#include "auction_state.h"

typedef struct {
    u8 pad0[0x12];
    u8 settledCount;
    u8 pad13;
    u8 slotDisabledFlags[4];
    struct {
        u8 active;
        u8 pad[3];
        s32 xFixed;
        s32 velocityFixed;
        s32 delay;
    } motionNodes[16];
} AuctionBidderTransferStateView;

extern AuctionControl gAuction;

void Auction_ResetBidderCountTransferState(int bidderIndex)
{
    AuctionBidderTransferStateView *bidderEntry = (AuctionBidderTransferStateView *)((u8 *)&gAuction.runtime->bidders[bidderIndex]);
    int i;
    bidderEntry->settledCount = 0;
    i = 0;
    goto c1;
b1:
    bidderEntry->slotDisabledFlags[i] = 0;
    i++;
c1:
    if (i < 4) goto b1;
    i = 0;
    goto c2;
b2:
    {
        bidderEntry->motionNodes[i].active = 0;
        bidderEntry->motionNodes[i].xFixed = 0;
        bidderEntry->motionNodes[i].velocityFixed = 0;
        bidderEntry->motionNodes[i].delay = 0;
    }
    i++;
c2:
    if (i < 16) goto b2;
}

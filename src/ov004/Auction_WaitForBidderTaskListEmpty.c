#include "auction_state.h"

extern AuctionControl gAuction;
typedef struct { u32 pad[3]; void (*yieldCallback)(int); } AuctionTaskYieldView;

#pragma opt_strength_reduction off
void Auction_WaitForBidderTaskListEmpty(AuctionTaskYieldView *task)
{
    u8 *auctionState;
    int i;

    for (;;) {
        auctionState = ((u8 *)gAuction.runtime);
        i = 0;
        goto cond;
body:
        if (*(u32 *)(auctionState + 0xa58 + i * 0x18) != 0) goto chk;
        i++;
cond:
        if (i < 0x20) goto body;
chk:
        if (i == 0x20) return;
        task->yieldCallback(1);
    }
}

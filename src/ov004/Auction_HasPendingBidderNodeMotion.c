#include "auction_state.h"

typedef struct {
    u8 pad0[0x10];
    s8 active;
    u8 pad11[7];
    struct { s8 active; u8 pad[15]; } motionNodes[16];
} AuctionBidderMotionEntryView;
typedef struct { u8 pad[0x114]; AuctionBidderMotionEntryView bidderEntries[6]; } AuctionStateBidderEntriesView;
extern AuctionControl gAuction;

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
int Auction_HasPendingBidderNodeMotion(void)
{
    int i, j;
    AuctionStateBidderEntriesView *auctionState;
    i = 0;
    goto cond;
body:
    auctionState = ((AuctionStateBidderEntriesView *)gAuction.runtime);
    {
        AuctionBidderMotionEntryView *bidderEntry = &auctionState->bidderEntries[i];
        if (bidderEntry->active != 0) {
            j = 0;
            goto jc;
jb:
            if (bidderEntry->motionNodes[j].active != 0) return 1;
            j++;
jc:
            if (j < 16) goto jb;
        }
    }
    i++;
cond:
    if (i < 6) goto body;
    return 0;
}

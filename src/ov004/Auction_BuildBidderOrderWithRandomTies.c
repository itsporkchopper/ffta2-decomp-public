#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "auction_state.h"

extern AuctionControl gAuction;
extern s8 gAuctionSelectedAreaId;
extern int Auction_GetAssignedBidder(int);
extern u32 Auction_GetAssignmentGroupIndex(s32);
extern u32 Auction_GetAssignmentGroupFlagMaskOne(s32);
extern int Auction_GetBidderListCount(void);
extern u32 Rand_NextU32(s32);
extern void Auction_SwapBidderOrderEntries(void *, int, int);

typedef struct { s8 bidderId; u8 pad[3]; s32 value; } BidderOrderEntry;
typedef struct {
    u8 pad0[0x12];
    s8 settledCount;
    s8 bidderId;
    u8 pad14[4];
    struct { s8 active; u8 pad[15]; } motionNodes[16];
} AuctionBidderOrderSourceView;

void Auction_BuildBidderOrderWithRandomTies(void)
{
    int priorityBidderId;
    BidderOrderEntry *bidderOrder;
    int sortValue, j, i, k;
    BidderOrderEntry *nextOrderEntry;

    bidderOrder = (BidderOrderEntry *)gAuction.runtime->bidderOrder;
    priorityBidderId = Auction_GetAssignedBidder(gAuctionSelectedAreaId);
    if (Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(gAuctionSelectedAreaId)) != 0) priorityBidderId = 0x20;
    i = 0;
    goto init_test;
init_body:
    bidderOrder[i].bidderId = -1;
    bidderOrder[i].value = 0;
    i++;
init_test:
    if (i < 6) goto init_body;

    i = 0;
    goto rows_test;
rows_body:
    {
        AuctionBidderOrderSourceView *bidderRecord = (AuctionBidderOrderSourceView *)((u8 *)&gAuction.runtime->bidders[i]);
        sortValue = bidderRecord->settledCount;
        j = 0;
        goto slots_test;
slots_body:
        if (bidderRecord->motionNodes[j].active != 0) sortValue++;
        j++;
slots_test:
        if (j < 16) goto slots_body;
        bidderOrder[i].bidderId = bidderRecord->bidderId;
        bidderOrder[i].value = sortValue;
    }
    i++;
rows_test:
    if (i < Auction_GetBidderListCount()) goto rows_body;

    i = 0;
    goto outer_test;
outer_body:
    j = i + 1;
    goto inner_test;
inner_body:
    if (bidderOrder[i].value > bidderOrder[j].value) goto inner_next;
    if (bidderOrder[i].value == bidderOrder[j].value) {
        if (priorityBidderId != bidderOrder[i].bidderId) {
            if (priorityBidderId == bidderOrder[j].bidderId) {
                Auction_SwapBidderOrderEntries(bidderOrder, i, j);
            } else if (bidderOrder[i].bidderId != 0x20) {
                if (bidderOrder[j].bidderId == 0x20) {
                    Auction_SwapBidderOrderEntries(bidderOrder, i, j);
                } else if (Rand_NextU32(0) & 1) {
                    Auction_SwapBidderOrderEntries(bidderOrder, i, j);
                }
            }
        }
    } else {
        Auction_SwapBidderOrderEntries(bidderOrder, i, j);
    }
inner_next:
    j++;
inner_test:
    if (j < Auction_GetBidderListCount()) goto inner_body;
    i++;
outer_test:
    if (i < Auction_GetBidderListCount()) goto outer_body;

    if (gAuction.runtime->roundExitChoice == 0) return;
    i = 0;
    goto c4;
b4:
    if (bidderOrder[i].bidderId == 0x20) {
        j = i;
        goto c4j;
b4j:
        k = j + 1;
        nextOrderEntry = &bidderOrder[k];
        bidderOrder[j].bidderId = nextOrderEntry->bidderId;
        bidderOrder[j].value = nextOrderEntry->value;
        j = k;
        nextOrderEntry->bidderId = -1;
        nextOrderEntry->value = 0;
c4j:
        if (j < Auction_GetBidderListCount() - 1) goto b4j;
    }
    i++;
c4:
    if (i < Auction_GetBidderListCount()) goto b4;
    (&bidderOrder[Auction_GetBidderListCount()])[-1].bidderId = 0x20;
    (&bidderOrder[Auction_GetBidderListCount()])[-1].value = 0;
}

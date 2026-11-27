#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
extern s8 gAuctionSelectedAreaId;
extern int Auction_GetAssignedBidder(int);
extern u32 Auction_GetAssignmentGroupIndex(s32);
extern u32 Auction_GetAssignmentGroupFlagMaskOne(s32);
extern int Auction_GetBidderListCount(void);
extern u32 Rand_NextU32(s32);
extern void Auction_SwapBidderOrderEntries(void *, int, int);

typedef struct { s8 id; u8 pad[3]; s32 val; } T;
typedef struct {
    u8 pad0[0x12];
    s8 n12;
    s8 bidderId;
    u8 pad14[4];
    struct { s8 used; u8 pad[15]; } slot[16];
} E;

void Auction_BuildBidderOrderWithRandomTies(void)
{
    int priorityBidderId;
    T *bidderOrder;
    int sortValue, j, i, k;
    T *nextOrderEntry;

    bidderOrder = (T *)(gAuction.p + 0x124 + 0x800);
    priorityBidderId = Auction_GetAssignedBidder(gAuctionSelectedAreaId);
    if (Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(gAuctionSelectedAreaId)) != 0) priorityBidderId = 0x20;
    i = 0;
    goto init_test;
init_body:
    bidderOrder[i].id = -1;
    bidderOrder[i].val = 0;
    i++;
init_test:
    if (i < 6) goto init_body;

    i = 0;
    goto rows_test;
rows_body:
    {
        E *bidderRecord = (E *)(gAuction.p + 0x114 + i * 0x118);
        sortValue = bidderRecord->n12;
        j = 0;
        goto slots_test;
slots_body:
        if (bidderRecord->slot[j].used != 0) sortValue++;
        j++;
slots_test:
        if (j < 16) goto slots_body;
        bidderOrder[i].id = bidderRecord->bidderId;
        bidderOrder[i].val = sortValue;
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
    if (bidderOrder[i].val > bidderOrder[j].val) goto inner_next;
    if (bidderOrder[i].val == bidderOrder[j].val) {
        if (priorityBidderId != bidderOrder[i].id) {
            if (priorityBidderId == bidderOrder[j].id) {
                Auction_SwapBidderOrderEntries(bidderOrder, i, j);
            } else if (bidderOrder[i].id != 0x20) {
                if (bidderOrder[j].id == 0x20) {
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

    if (*(s32 *)(gAuction.p + 0x9f0) == 0) return;
    i = 0;
    goto c4;
b4:
    if (bidderOrder[i].id == 0x20) {
        j = i;
        goto c4j;
b4j:
        k = j + 1;
        nextOrderEntry = &bidderOrder[k];
        bidderOrder[j].id = nextOrderEntry->id;
        bidderOrder[j].val = nextOrderEntry->val;
        j = k;
        nextOrderEntry->id = -1;
        nextOrderEntry->val = 0;
c4j:
        if (j < Auction_GetBidderListCount() - 1) goto b4j;
    }
    i++;
c4:
    if (i < Auction_GetBidderListCount()) goto b4;
    (&bidderOrder[Auction_GetBidderListCount()])[-1].id = 0x20;
    (&bidderOrder[Auction_GetBidderListCount()])[-1].val = 0;
}

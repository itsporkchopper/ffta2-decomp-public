#include "auction_state.h"

extern int Auction_GetBidderListCount(void);
extern int Auction_FindBidderIndex(int);
extern int Auction_FindLastActiveBidderSlot(int);
extern void Auction_SwapBidderOrderEntries(void *, int, int);

typedef struct { s8 bidderId; u8 pad[3]; s32 sortValue; } BidderOrderEntry;
typedef struct {
    u8 pad0[0x12];
    s8 settledCount;
    s8 bidderId;
    u8 pad14[4];
    struct { s8 used; u8 pad[15]; } slot[16];
} E;
typedef struct {
    u8 pad0[0x114];
    E bidders[6];
    u8 pad_a[0x924 - 0x114 - 6 * 0x118];
    BidderOrderEntry bidderOrder[6];
    u8 pad_b[0x9f0 - 0x924 - 6 * 8];
    s32 f9f0;
} D;
extern AuctionControl gAuction;


#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Auction_BuildBidderOrderWithSlotTies(void)
{
    E *bidderRecord;
    int sortValue;
    BidderOrderEntry *t;
    int firstLastSlot;
    BidderOrderEntry *nextEntry;
    int secondLastSlot;
    BidderOrderEntry *bidderOrder;
    int j;
    int i;
    int k;

    bidderOrder = ((D *)gAuction.runtime)->bidderOrder;
    i = 0;
    goto c1;
b1:
    bidderOrder[i].bidderId = -1;
    bidderOrder[i].sortValue = 0;
    i++;
c1:
    if (i < 6) goto b1;

    i = 0;
    goto c2;
b2:
    {
        bidderRecord = &((D *)gAuction.runtime)->bidders[i];
        j = 0;
        sortValue = bidderRecord->settledCount;
        goto c2j;
b2j:
        if (bidderRecord->slot[j].used != 0) sortValue++;
        j++;
c2j:
        if (j < 16) goto b2j;
        bidderOrder[i].bidderId = bidderRecord->bidderId;
        bidderOrder[i].sortValue = sortValue;
    }
    i++;
c2:
    if (i < Auction_GetBidderListCount()) goto b2;

    i = 0;
    goto c3;
b3:
    j = i + 1;
    goto c3j;
b3j:
    if (bidderOrder[i].sortValue > bidderOrder[j].sortValue) goto next;
    if (bidderOrder[i].sortValue == bidderOrder[j].sortValue) {
        firstLastSlot = Auction_FindLastActiveBidderSlot(Auction_FindBidderIndex(bidderOrder[i].bidderId));
        secondLastSlot = Auction_FindLastActiveBidderSlot(Auction_FindBidderIndex(bidderOrder[j].bidderId));
        if (firstLastSlot == 4) firstLastSlot = -1;
        if (secondLastSlot == 4) secondLastSlot = -1;
        if (firstLastSlot < secondLastSlot) Auction_SwapBidderOrderEntries(bidderOrder, i, j);
    } else {
        Auction_SwapBidderOrderEntries(bidderOrder, i, j);
    }
next:
    j++;
c3j:
    if (j < Auction_GetBidderListCount()) goto b3j;
    i++;
c3:
    if (i < Auction_GetBidderListCount()) goto b3;

    if (gAuction.runtime->roundExitChoice == 0) return;
    i = 0;
    goto c4;
b4:
    if (bidderOrder[i].bidderId == 0x20) {
        j = i;
        goto c4j;
b4j:
        k = j + 1;
        nextEntry = &bidderOrder[k];
        bidderOrder[j].bidderId = nextEntry->bidderId;
        bidderOrder[j].sortValue = nextEntry->sortValue;
        j = k;
        nextEntry->bidderId = -1;
        nextEntry->sortValue = 0;
c4j:
        if (j < Auction_GetBidderListCount() - 1) goto b4j;
    }
    i++;
c4:
    if (i < Auction_GetBidderListCount()) goto b4;
    (&bidderOrder[Auction_GetBidderListCount()])[-1].bidderId = 0x20;
    (&bidderOrder[Auction_GetBidderListCount()])[-1].sortValue = 0;
}

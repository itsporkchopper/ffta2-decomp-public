#include "types.h"

extern int Auction_GetBidderListCount(void);
extern int Auction_FindBidderIndex(int);
extern int Auction_FindLastActiveBidderSlot(int);
extern void Auction_SwapBidderOrderEntries(void *, int, int);

typedef struct { s8 id; u8 pad[3]; s32 val; } T;
typedef struct {
    u8 pad0[0x12];
    s8 n12;
    s8 bidderId;
    u8 pad14[4];
    struct { s8 used; u8 pad[15]; } slot[16];
} E;
typedef struct {
    u8 pad0[0x114];
    E bidders[6];
    u8 pad_a[0x924 - 0x114 - 6 * 0x118];
    T bidderOrder[6];
    u8 pad_b[0x9f0 - 0x924 - 6 * 8];
    s32 f9f0;
} D;
typedef struct { u32 a; u32 i; D *d; } G;
extern G gAuction;


#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Auction_BuildBidderOrderWithSlotTies(void)
{
    E *bidderRecord;
    int sortValue;
    T *t;
    int firstLastSlot;
    T *src;
    int secondLastSlot;
    T *bidderOrder;
    int j;
    int i;
    int k;

    bidderOrder = gAuction.d->bidderOrder;
    i = 0;
    goto c1;
b1:
    bidderOrder[i].id = -1;
    bidderOrder[i].val = 0;
    i++;
c1:
    if (i < 6) goto b1;

    i = 0;
    goto c2;
b2:
    {
        bidderRecord = &gAuction.d->bidders[i];
        j = 0;
        sortValue = bidderRecord->n12;
        goto c2j;
b2j:
        if (bidderRecord->slot[j].used != 0) sortValue++;
        j++;
c2j:
        if (j < 16) goto b2j;
        bidderOrder[i].id = bidderRecord->bidderId;
        bidderOrder[i].val = sortValue;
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
    if (bidderOrder[i].val > bidderOrder[j].val) goto next;
    if (bidderOrder[i].val == bidderOrder[j].val) {
        firstLastSlot = Auction_FindLastActiveBidderSlot(Auction_FindBidderIndex(bidderOrder[i].id));
        secondLastSlot = Auction_FindLastActiveBidderSlot(Auction_FindBidderIndex(bidderOrder[j].id));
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

    if (gAuction.d->f9f0 == 0) return;
    i = 0;
    goto c4;
b4:
    if (bidderOrder[i].id == 0x20) {
        j = i;
        goto c4j;
b4j:
        k = j + 1;
        src = &bidderOrder[k];
        bidderOrder[j].id = src->id;
        bidderOrder[j].val = src->val;
        j = k;
        src->id = -1;
        src->val = 0;
c4j:
        if (j < Auction_GetBidderListCount() - 1) goto b4j;
    }
    i++;
c4:
    if (i < Auction_GetBidderListCount()) goto b4;
    (&bidderOrder[Auction_GetBidderListCount()])[-1].id = 0x20;
    (&bidderOrder[Auction_GetBidderListCount()])[-1].val = 0;
}

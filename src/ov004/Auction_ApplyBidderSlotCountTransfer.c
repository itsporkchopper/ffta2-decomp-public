#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
extern const s8 gAuctionBidderSlotTransferCounts[];

typedef struct {
    u8 *ptr[4];
    u8 pad10;
    s8 sel;
    s8 cap;
    u8 pad13;
    s8 flag[4];
} E;

void Auction_ApplyBidderSlotCountTransfer(int idx, int k)
{
    E *e = (E *)(gAuction.p + 0x114 + idx * 0x118);
    int m;
    u8 *q;

    if ((u8)(s8)(k - 4) <= 1) {
        e->sel = 4;
        return;
    }
    if (((u32 *)e)[k] == 0) return;
    if (e->flag[k] != 0) return;
    e->sel = k;
    m = gAuctionBidderSlotTransferCounts[e->sel];
    if (m == 0) return;
    q = ((u8 **)e)[e->sel];
    if (*q == 0) return;
    *q = *q - 1;
    e->sel = 4;
    e->cap = e->cap + m;
}

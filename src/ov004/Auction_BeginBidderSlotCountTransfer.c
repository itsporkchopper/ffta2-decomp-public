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
    struct { s8 used; u8 pad[3]; u32 a; u32 b; u32 c; } slot[16];
} E;

#pragma opt_strength_reduction off
void Auction_BeginBidderSlotCountTransfer(int idx, int k)
{
    E *e = (E *)(gAuction.p + 0x114 + idx * 0x118);
    int m, n, i, cnt;
    u8 *q;

    if ((u8)(s8)(k - 4) <= 1) {
        e->sel = 4;
        return;
    }
    if (((u32 *)e)[k] == 0) return;
    if (e->flag[k] != 0) return;
    e->sel = k;
    m = gAuctionBidderSlotTransferCounts[e->sel];
    if (e->cap + m >= 0x22) m = 0x22 - e->cap;
    if (m == 0) return;
    q = ((u8 **)e)[e->sel];
    cnt = *q;
    if (cnt == 0) return;
    n = 0;
    *q = cnt - 1;
    e->sel = 4;
    i = 0;
    goto cond;
body:
    if (e->slot[i].used == 0) {
        e->slot[i].used = 1;
        e->slot[i].a = 0x140000;
        e->slot[i].c = n << 2;
        e->slot[i].b = 0;
        n++;
        if (--m == 0) return;
    }
    i++;
cond:
    if (i < 16) goto body;
}

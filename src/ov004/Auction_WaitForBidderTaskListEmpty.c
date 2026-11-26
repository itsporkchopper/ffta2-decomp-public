#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
typedef struct { u32 pad[3]; void (*cb)(int); } A;

#pragma opt_strength_reduction off
void Auction_WaitForBidderTaskListEmpty(A *arg)
{
    u8 *b;
    int i;

    for (;;) {
        b = gAuction.p;
        i = 0;
        goto cond;
body:
        if (*(u32 *)(b + 0xa58 + i * 0x18) != 0) goto chk;
        i++;
cond:
        if (i < 0x20) goto body;
chk:
        if (i == 0x20) return;
        arg->cb(1);
    }
}

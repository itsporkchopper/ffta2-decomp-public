#include "types.h"

typedef struct { u32 a; u8 *p; u8 *q; } G;
extern G gAuction;

void Auction_ResetBidderSlotSelections(void)
{
    s32 i = 0;
    s32 v = 4;
    goto cond;
body:
    ((s32 *)(gAuction.q + 0x68))[i] = v;
    i++;
cond:
    if (i < 6) goto body;
}

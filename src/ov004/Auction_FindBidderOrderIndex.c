#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
extern int Auction_GetBidderListCount(void);

#pragma opt_strength_reduction off
int Auction_FindBidderOrderIndex(int bidderId)
{
    int i = 0;
    goto cond;
body:
    if (bidderId == *(s8 *)(gAuction.p + i * 8 + 0x924)) goto done;
    i++;
cond:
    if (i < Auction_GetBidderListCount()) goto body;
done:
    return i;
}

#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
extern int func_020e8b6c(void);

#pragma opt_strength_reduction off
int Auction_FindBidderOrderIndex(int bidderId)
{
    int i = 0;
    goto cond;
body:
    if (bidderId == *(s8 *)(gAuction.p + i * 8 + 0x924)) goto done;
    i++;
cond:
    if (i < func_020e8b6c()) goto body;
done:
    return i;
}

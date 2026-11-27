#include "types.h"

extern u8 gAuctionBidderResultFlags[];

#pragma opt_strength_reduction off
void AuctionSub_ClearBidderResultFlags(void)
{
    s32 i = 0;
    u8 z = 0;
    goto c;
b:
    gAuctionBidderResultFlags[i] = z;
    i++;
c:
    if (i < 4) goto b;
}
#pragma opt_strength_reduction reset

#include "types.h"

typedef struct { u32 a; u8 *p; u8 *q; } G;
extern G gAuction;
typedef struct { u8 pad[0x118]; } E;

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
s32 Auction_FindBidderIndex(s32 bidderId)
{
    u8 *auctionState;
    s32 bidderIndex = 0;
    goto cond;
body:
    auctionState = gAuction.q;
    if (bidderId == *(s8 *)((u8 *)&((E *)auctionState)[bidderIndex] + 0x127)) goto out;
    bidderIndex++;
cond:
    if (bidderIndex < 6) goto body;
out:
    return bidderIndex;
}
#pragma opt_strength_reduction reset

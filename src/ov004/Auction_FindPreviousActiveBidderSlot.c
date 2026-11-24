#include "types.h"

extern BOOL Auction_IsBidderSlotActive(s32 a, s32 b);

s32 Auction_FindPreviousActiveBidderSlot(s32 a, s32 b)
{
    goto cond;
body:
    if (Auction_IsBidderSlotActive(a, b)) return b;
    b--;
cond:
    if (b >= 0) goto body;
    return 4;
}

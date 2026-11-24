#include "types.h"

extern BOOL Auction_IsBidderSlotActive(s32 a, s32 b);

s32 Auction_FindLastActiveBidderSlot(s32 a)
{
    s32 i;
    s32 r = 4;
    i = 0;
    goto cond;
body:
    if (Auction_IsBidderSlotActive(a, i)) r = i;
    i++;
cond:
    if (i <= 3) goto body;
    return r;
}

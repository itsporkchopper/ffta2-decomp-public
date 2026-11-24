#include "types.h"

extern BOOL Auction_IsBidderSlotActive(s32 a, s32 b);
extern u32 Rand_NextU32(u32 a);

s32 Auction_SelectActiveBidderSlotDescending(s32 a, s32 b, u32 c)
{
    s32 i;
    s32 r = 4;
    i = 3;
    goto cond;
body:
    if (Auction_IsBidderSlotActive(a, i)) {
        if (Rand_NextU32(0) % 50 < c) return i;
        r = i;
    }
    i--;
cond:
    if (i >= b) goto body;
    return r;
}

#include "types.h"

extern BOOL Auction_IsBidderSlotActive(s32 a, s32 b);
extern u32 Rand_NextU32(u32 a);

s32 Auction_SelectActiveBidderSlotAscending(s32 bidderIndex, s32 upperBound, u32 randomThreshold)
{
    s32 slotIndex = 0;
    s32 fallbackSlot = 4;
    goto cond;
body:
    if (Auction_IsBidderSlotActive(bidderIndex, slotIndex)) {
        if (Rand_NextU32(0) % 50 < randomThreshold) return slotIndex;
        fallbackSlot = slotIndex;
    }
    slotIndex++;
cond:
    if (slotIndex <= upperBound) goto body;
    return fallbackSlot;
}

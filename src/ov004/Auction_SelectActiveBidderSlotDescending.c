#include "types.h"

extern BOOL Auction_IsBidderSlotActive(s32 a, s32 b);
extern u32 Rand_NextU32(u32 a);

s32 Auction_SelectActiveBidderSlotDescending(s32 bidderIndex, s32 lowerBound, u32 randomThreshold)
{
    s32 slotIndex;
    s32 fallbackSlot = 4;
    slotIndex = 3;
    goto cond;
body:
    if (Auction_IsBidderSlotActive(bidderIndex, slotIndex)) {
        if (Rand_NextU32(0) % 50 < randomThreshold) return slotIndex;
        fallbackSlot = slotIndex;
    }
    slotIndex--;
cond:
    if (slotIndex >= lowerBound) goto body;
    return fallbackSlot;
}

#include "types.h"

extern BOOL Auction_IsBidderSlotActive(s32 a, s32 b);

s32 Auction_FindPreviousActiveBidderSlot(s32 bidderIndex, s32 slotIndex)
{
    goto cond;
body:
    if (Auction_IsBidderSlotActive(bidderIndex, slotIndex)) return slotIndex;
    slotIndex--;
cond:
    if (slotIndex >= 0) goto body;
    return 4;
}

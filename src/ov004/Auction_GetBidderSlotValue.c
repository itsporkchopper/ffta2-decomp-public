#include "auction_state.h"

extern AuctionControl gAuction;

u32 Auction_GetBidderSlotValue(s32 bidderIndex, s32 slotIndex)
{
    u8 *bidderEntry = (u8 *)&gAuction.runtime->bidders[bidderIndex];
    u8 *slotValueAddress = ((u8 **)bidderEntry)[slotIndex];
    if (slotValueAddress != 0 && *slotValueAddress != 0) {
        if (((s8 *)(bidderEntry + slotIndex))[0x14] == 0) return *slotValueAddress;
    }
    return 0;
}

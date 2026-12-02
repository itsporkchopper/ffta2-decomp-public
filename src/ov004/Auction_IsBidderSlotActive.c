#include "auction_state.h"

extern AuctionControl gAuction;

typedef struct { u8 *ptr[1]; } P;

BOOL Auction_IsBidderSlotActive(s32 bidderIndex, s32 slotIndex)
{
    u8 *bidderEntry = (u8 *)&gAuction.runtime->bidders[bidderIndex];
    u8 *slotValueAddress = ((u8 **)bidderEntry)[slotIndex];
    if (slotValueAddress != 0 && *slotValueAddress != 0) {
        if (((s8 *)(bidderEntry + slotIndex))[0x14] == 0) return 1;
    }
    return 0;
}

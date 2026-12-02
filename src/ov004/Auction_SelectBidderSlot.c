#include "auction_state.h"
#pragma opt_propagation off

extern AuctionControl gAuction;
extern void Auction_PlaySound(s32);

void Auction_SelectBidderSlot(s32 slotIndex)
{
    AuctionRuntime *auctionState = gAuction.runtime;
    u8 **slotValuePointers = (u8 **)auctionState->bidders;
    u8 *slotValue = slotValuePointers[slotIndex];
    if (slotValue == 0) return;
    if (*slotValue != 0) {
        if (auctionState->bidderSelectedSlots[0] == slotIndex) return;
        auctionState->bidderSelectedSlots[0] = slotIndex;
        Auction_PlaySound(8);
    } else {
        if (auctionState->bidderSelectedSlots[0] == 4) return;
        auctionState->bidderSelectedSlots[0] = 4;
        Auction_PlaySound(0xb);
    }
}

#include "auction_state.h"

extern AuctionControl gAuction;
extern void Auction_SelectBidderSlot(s32);
extern void Auction_PlaySound(s32);

void Auction_HandleBidderSlotInput(u32 pressedMask, u32 heldMask)
{
    AuctionRuntime *auctionState = gAuction.runtime;
    u32 inputMask;
    if (auctionState->progressThresholdIndex >= auctionState->progressThresholdCount) return;
    inputMask = pressedMask | heldMask;
    if (inputMask & 1) {
        Auction_SelectBidderSlot(2);
        return;
    }
    if (inputMask & 2) {
        Auction_SelectBidderSlot(1);
        return;
    }
    if (inputMask & 0x400) {
        Auction_SelectBidderSlot(3);
        return;
    }
    if (inputMask & 0x800) {
        Auction_SelectBidderSlot(0);
        return;
    }
    if (inputMask & 0x100) {
        if (auctionState->bidderSelectedSlots[0] == 4 && !(pressedMask & 0x100)) return;
        auctionState->bidderSelectedSlots[0] = 4;
        Auction_PlaySound(8);
    }
}

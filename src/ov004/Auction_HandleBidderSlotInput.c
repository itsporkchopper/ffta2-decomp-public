#include "types.h"

typedef struct { u8 pad0[0x68]; s32 selectedSlot; u8 pad1[0xcc-0x6c]; s32 lim; u8 pad2[0x96d-0xd0]; s8 cur; } D;
typedef struct { u8 *p; u32 b; D *d; } G;
extern G gAuction;
extern void Auction_SelectBidderSlot(s32);
extern void Auction_PlaySound(s32);

void Auction_HandleBidderSlotInput(u32 pressedMask, u32 heldMask)
{
    D *auctionState = gAuction.d;
    u32 inputMask;
    if (auctionState->cur >= auctionState->lim) return;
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
        if (auctionState->selectedSlot == 4 && !(pressedMask & 0x100)) return;
        auctionState->selectedSlot = 4;
        Auction_PlaySound(8);
    }
}

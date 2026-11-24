#include "types.h"
#pragma opt_propagation off

typedef struct { u8 pad0[0x68]; s32 selectedSlot; u8 pad1[0x114-0x6c]; u8 *arr[8]; } D;
typedef struct { u8 *p; u32 b; D *d; } G;
extern G gAuction;
extern void Auction_PlaySound(s32);

void Auction_SelectBidderSlot(s32 slotIndex)
{
    D *auctionState = gAuction.d;
    u8 **slotValuePointers = (u8 **)((u8 *)auctionState + 0x114);
    u8 *slotValue = slotValuePointers[slotIndex];
    if (slotValue == 0) return;
    if (*slotValue != 0) {
        if (auctionState->selectedSlot == slotIndex) return;
        auctionState->selectedSlot = slotIndex;
        Auction_PlaySound(8);
    } else {
        if (auctionState->selectedSlot == 4) return;
        auctionState->selectedSlot = 4;
        Auction_PlaySound(0xb);
    }
}

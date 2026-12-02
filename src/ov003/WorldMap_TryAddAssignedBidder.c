#include "types.h"

extern s32 WorldMap_IsAreaEntryEnabled(u32 n);
extern s32 Auction_GetAssignedBidder(u32 a);
extern void WorldMap_TryAddBidder(s32 bidderId);

void WorldMap_TryAddAssignedBidder(u32 assignmentSlot)
{
    s32 bidderId;
    if (assignmentSlot == 0) return;
    if (WorldMap_IsAreaEntryEnabled(assignmentSlot) == 0) return;
    bidderId = Auction_GetAssignedBidder(assignmentSlot);
    if (bidderId == 0x20) return;
    WorldMap_TryAddBidder(bidderId);
}

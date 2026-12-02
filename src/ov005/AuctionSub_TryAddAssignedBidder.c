#include "types.h"

extern s32 WorldMap_IsAreaEntryEnabled(s32);
extern s32 Auction_GetAssignedBidder(s32);
extern void AuctionSub_TryAddBidder(s32);

void AuctionSub_TryAddAssignedBidder(s32 areaId)
{
    s32 assignedBidderId;
    if (areaId == 0) return;
    if (WorldMap_IsAreaEntryEnabled(areaId) == 0) return;
    assignedBidderId = Auction_GetAssignedBidder(areaId);
    if (assignedBidderId == 0x20) return;
    AuctionSub_TryAddBidder(assignedBidderId);
}

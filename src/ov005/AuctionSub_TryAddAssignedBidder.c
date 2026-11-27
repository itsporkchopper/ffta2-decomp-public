#include "types.h"

extern s32 WorldMap_IsAreaEntryEnabled(s32);
extern s32 Auction_GetAssignedBidder(s32);
extern void AuctionSub_TryAddBidder(s32);

void AuctionSub_TryAddAssignedBidder(s32 v)
{
    s32 r;
    if (v == 0) return;
    if (WorldMap_IsAreaEntryEnabled(v) == 0) return;
    r = Auction_GetAssignedBidder(v);
    if (r == 0x20) return;
    AuctionSub_TryAddBidder(r);
}

#include "types.h"

extern u8 *gAuctionSub;
extern s32 WorldMap_IsAreaEntryEnabled(s32);
extern s32 Auction_GetAssignedBidder(s32);
extern u8 *Auction_GetAssignmentCountWeights(s32);
extern u8 *Auction_GetBidderData(s32);
extern u32 Rand_NextU32(s32);
extern void AuctionSub_TryAddBidder(s32);

void AuctionSub_TryAddAssignedBidderByChance(s32 v, s32 k)
{
    s32 idx;
    s32 sum;
    u8 *p;
    u8 *q;
    u32 r;
    if (v == 0) return;
    if (WorldMap_IsAreaEntryEnabled(v) == 0) return;
    idx = Auction_GetAssignedBidder(v);
    if (idx == 0x20) return;
    p = Auction_GetAssignmentCountWeights((gAuctionSub + idx)[0x10]);
    sum = p[0];
    q = Auction_GetBidderData(idx);
    if (k == 2) sum += q[5];
    if (k == 5) sum += q[6];
    if (k == 9) sum += q[7];
    if (k == 10) sum += q[8];
    if (k == 0x11) sum += q[9];
    if (sum > 99) sum = 99;
    if (sum == 0) return;
    r = Rand_NextU32(0);
    if (r % 100 > sum) return;
    AuctionSub_TryAddBidder(idx);
}

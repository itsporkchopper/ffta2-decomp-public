#include "auction_data.h"
#include "auction_sub_state.h"

extern AuctionSubState *gAuctionSub;
extern s32 WorldMap_IsAreaEntryEnabled(s32);
extern s32 Auction_GetAssignedBidder(s32);
extern u32 Rand_NextU32(s32);
extern void AuctionSub_TryAddBidder(s32);

void AuctionSub_TryAddAssignedBidderByChance(s32 areaId, s32 auctionAreaId)
{
    s32 assignedBidderId;
    s32 chancePercent;
    AuctionByteRow *countWeights;
    AuctionBidderData *bidderData;
    u32 randomValue;
    if (areaId == 0) return;
    if (WorldMap_IsAreaEntryEnabled(areaId) == 0) return;
    assignedBidderId = Auction_GetAssignedBidder(areaId);
    if (assignedBidderId == 0x20) return;
    countWeights = Auction_GetAssignmentCountWeights(gAuctionSub->bidderAssignmentCounts[assignedBidderId]);
    chancePercent = countWeights->values[0];
    bidderData = Auction_GetBidderData(assignedBidderId);
    if (auctionAreaId == 2) chancePercent += bidderData->chanceByKind[0];
    if (auctionAreaId == 5) chancePercent += bidderData->chanceByKind[1];
    if (auctionAreaId == 9) chancePercent += bidderData->chanceByKind[2];
    if (auctionAreaId == 10) chancePercent += bidderData->chanceByKind[3];
    if (auctionAreaId == 0x11) chancePercent += bidderData->chanceByKind[4];
    if (chancePercent > 99) chancePercent = 99;
    if (chancePercent == 0) return;
    randomValue = Rand_NextU32(0);
    if (randomValue % 100 > chancePercent) return;
    AuctionSub_TryAddBidder(assignedBidderId);
}

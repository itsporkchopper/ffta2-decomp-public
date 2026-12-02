#include "auction_data.h"
#include "world_map_state.h"

extern WorldMapState *gWorldMap;
extern u8 gAuctionFirstBidderId[];
extern s32 gAuctionBidderListCount;
extern s32 SaveData_GetFlag(u32 flagId);
extern s32 Auction_GetBidderListCount(void);

#pragma opt_strength_reduction off
void WorldMap_TryAddBidder(u32 bidderId)
{
    s32 bidderListIndex;
    u32 exclusionSaveFlagId = Auction_GetBidderData(bidderId)->exclusionSaveFlagId;
    if (exclusionSaveFlagId != 0 && SaveData_GetFlag(exclusionSaveFlagId) != 0) return;
    bidderListIndex = 0;
    goto cond;
body:
    if (gAuctionFirstBidderId[bidderListIndex] == bidderId) goto done;
    bidderListIndex++;
cond:
    if (bidderListIndex < Auction_GetBidderListCount()) goto body;
done:
    if (bidderListIndex != Auction_GetBidderListCount()) return;
    if (bidderListIndex >= gWorldMap->bidderCountLimit) return;
    gAuctionFirstBidderId[gAuctionBidderListCount] = bidderId;
    gAuctionBidderListCount = gAuctionBidderListCount + 1;
}

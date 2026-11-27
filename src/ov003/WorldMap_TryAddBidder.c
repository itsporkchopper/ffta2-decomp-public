#include "types.h"

typedef struct WorldMapBidderListLimitView { u8 pad[0x88b0]; s32 bidderCountLimit; } WorldMapBidderListLimitView;
typedef struct AuctionBidderExclusionFlagView { u8 pad[0x2a]; u16 exclusionSaveFlagId; } AuctionBidderExclusionFlagView;
extern WorldMapBidderListLimitView *gWorldMap;
extern u8 gAuctionFirstBidderId[];
extern s32 gAuctionBidderListCount;
extern AuctionBidderExclusionFlagView *Auction_GetBidderData(void);
extern s32 SaveData_GetFlag(u32 flagId);
extern s32 Auction_GetBidderListCount(void);

#pragma opt_strength_reduction off
void WorldMap_TryAddBidder(u32 bidderId)
{
    s32 bidderListIndex;
    u32 exclusionSaveFlagId = Auction_GetBidderData()->exclusionSaveFlagId;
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

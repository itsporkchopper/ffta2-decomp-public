#include "types.h"

typedef struct WorldMapBidderListLimitsAccess { u8 pad[0x88ac]; s32 bidderCountTarget; s32 bidderCountLimit; } WorldMapBidderListLimitsAccess;
typedef struct WorldMapGroupSeedAccess { u8 pad[6]; u8 b[6]; } WorldMapGroupSeedAccess;
extern WorldMapBidderListLimitsAccess *gWorldMap;
extern WorldMapGroupSeedAccess *Auction_GetAssignmentGroupData(void);
extern void WorldMap_TryAddAssignedBidder(u32 a);

void WorldMap_SeedAuctionBidderList(void)
{
    WorldMapGroupSeedAccess *groupSeed = Auction_GetAssignmentGroupData();
    gWorldMap->bidderCountTarget = groupSeed->b[0];
    gWorldMap->bidderCountLimit = groupSeed->b[1];
    WorldMap_TryAddAssignedBidder(groupSeed->b[2]);
    WorldMap_TryAddAssignedBidder(groupSeed->b[3]);
    WorldMap_TryAddAssignedBidder(groupSeed->b[4]);
    WorldMap_TryAddAssignedBidder(groupSeed->b[5]);
}

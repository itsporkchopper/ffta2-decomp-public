#include "auction_data.h"
#include "world_map_state.h"

extern WorldMapState *gWorldMap;
extern void WorldMap_TryAddAssignedBidder(u32 assignmentSlot);

void WorldMap_SeedAuctionBidderList(s32 groupIndex)
{
    AuctionAssignmentGroupData *groupSeed = Auction_GetAssignmentGroupData(groupIndex);
    gWorldMap->bidderCountTarget = groupSeed->bidderCountTarget;
    gWorldMap->bidderCountLimit = groupSeed->bidderCountLimit;
    WorldMap_TryAddAssignedBidder(groupSeed->linkedAreaIds[0]);
    WorldMap_TryAddAssignedBidder(groupSeed->linkedAreaIds[1]);
    WorldMap_TryAddAssignedBidder(groupSeed->linkedAreaIds[2]);
    WorldMap_TryAddAssignedBidder(groupSeed->linkedAreaIds[3]);
}

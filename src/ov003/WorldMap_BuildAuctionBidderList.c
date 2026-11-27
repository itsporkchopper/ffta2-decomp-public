#include "types.h"

extern s32 gAuctionBidderListCount;
extern void WorldMap_CountAssignmentsByBidder(void);
extern void WorldMap_SeedAuctionBidderList(u32 a);
extern void WorldMap_AddAuctionBidderCandidates(u32 a);

void WorldMap_BuildAuctionBidderList(u32 unused, u32 groupIndex, u32 groupSelector)
{
    WorldMap_CountAssignmentsByBidder();
    gAuctionBidderListCount = 0;
    WorldMap_SeedAuctionBidderList(groupIndex);
    WorldMap_AddAuctionBidderCandidates(groupSelector);
}

#include "types.h"

extern s32 data_021318a8;
extern void WorldMap_CountAssignmentsByBidder(void);
extern void WorldMap_SeedAuctionBidderList(u32 a);
extern void WorldMap_AddAuctionBidderCandidates(u32 a);

void WorldMap_BuildAuctionBidderList(u32 a, u32 b, u32 c)
{
    WorldMap_CountAssignmentsByBidder();
    data_021318a8 = 0;
    WorldMap_SeedAuctionBidderList(b);
    WorldMap_AddAuctionBidderCandidates(c);
}

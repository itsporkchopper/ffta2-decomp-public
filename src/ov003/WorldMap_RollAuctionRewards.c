#include "types.h"
extern u32 Auction_GetAssignmentGroupFlagMaskOne(u32 i);
extern void WorldMap_RollAuctionAreaReward(u32 idx);
extern void WorldMap_RollAuctionReward(u32 a, u32 b);
void WorldMap_RollAuctionRewards(u8 *assignmentGroupData, u32 assignmentGroupIndex)
{
    if (Auction_GetAssignmentGroupFlagMaskOne(assignmentGroupIndex) == 0) {
        return;
    }
    WorldMap_RollAuctionAreaReward(assignmentGroupData[8]);
    WorldMap_RollAuctionAreaReward(assignmentGroupData[9]);
    WorldMap_RollAuctionAreaReward(assignmentGroupData[10]);
    WorldMap_RollAuctionAreaReward(assignmentGroupData[11]);
    WorldMap_RollAuctionReward(assignmentGroupIndex, assignmentGroupData[0]);
}

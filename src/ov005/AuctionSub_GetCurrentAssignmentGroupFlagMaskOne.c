#include "auction_sub_state.h"

extern AuctionSubState *gAuctionSub;
extern u32 Auction_GetAssignmentGroupFlagMaskOne(s32 assignmentGroupIndex);

s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void)
{
    return Auction_GetAssignmentGroupFlagMaskOne(gAuctionSub->assignmentGroupIndex);
}

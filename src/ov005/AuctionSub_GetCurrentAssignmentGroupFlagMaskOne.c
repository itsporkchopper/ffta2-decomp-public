#include "types.h"

extern u8 *gAuctionSub;
extern void Auction_GetAssignmentGroupFlagMaskOne(u32);

void AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void)
{
    Auction_GetAssignmentGroupFlagMaskOne(*(u32 *)(gAuctionSub + 0x3e8));
}

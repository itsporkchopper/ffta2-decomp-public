#include "types.h"

extern u8 *gAuctionSub;
extern void Auction_GetAssignmentGroupFlagMaskOne(u32);

void func_ov005_021335f8(void)
{
    Auction_GetAssignmentGroupFlagMaskOne(*(u32 *)(gAuctionSub + 0x3e8));
}

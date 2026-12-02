#include "auction_sub_state.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

extern AuctionSubState *gAuctionSub;
extern s32 SaveData_GetByteVariable(u16);

#pragma opt_strength_reduction off
void AuctionSub_CountSavedVariableValues(void)
{
    s32 bidderId, variableIndex, assignedBidderId;
    bidderId = 0;
    goto c1;
b1:
    gAuctionSub->bidderAssignmentCounts[bidderId] = 0;
    bidderId++;
c1:
    if (bidderId <= 0x20) goto b1;
    bidderId = 0;
    goto c2;
b2:
    variableIndex = 0xaa;
    goto c3;
b3:
    assignedBidderId = SaveData_GetByteVariable(variableIndex);
    if (assignedBidderId == bidderId) {
        u32 b = (u32)gAuctionSub->bidderAssignmentCounts; *(u8 *)(b + bidderId) += 1;
    }
    variableIndex++;
c3:
    if (variableIndex <= 0xbd) goto b3;
    bidderId++;
c2:
    if (bidderId <= 0x1f) goto b2;
}
#pragma opt_strength_reduction reset

#pragma opt_lifetimes reset
#pragma opt_propagation reset

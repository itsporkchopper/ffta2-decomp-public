#include "save_data.h"
extern SaveAuctionState *Auction_GetSavedState(void);
u32 Auction_GetAssignmentGroupFlagMaskTwo(s32 assignmentGroupIndex)
{
    SaveAuctionState *savedState = Auction_GetSavedState();
    if (assignmentGroupIndex < 0) return 0;
    return savedState->groupFlags[assignmentGroupIndex] & 2;
}

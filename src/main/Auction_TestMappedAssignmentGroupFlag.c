#include "save_data.h"

extern u32 Auction_GetAssignmentGroupIndex(u32 groupOrAssignmentSelector);
extern SaveAuctionState *Auction_GetSavedState(void);
u32 Auction_TestMappedAssignmentGroupFlag(u32 groupOrAssignmentSelector)
{
    u32 assignmentGroupIndex = Auction_GetAssignmentGroupIndex(groupOrAssignmentSelector);
    SaveAuctionState *savedState = Auction_GetSavedState();
    switch (assignmentGroupIndex) {
    case 1: if (((u32)savedState->flagBytes[0] << 30) >> 31) return 1; return 0;
    case 2: if (((u32)savedState->flagBytes[0] << 29) >> 31) return 1; return 0;
    case 3: if (((u32)savedState->flagBytes[0] << 28) >> 31) return 1; return 0;
    case 4: if (((u32)savedState->flagBytes[0] << 27) >> 31) return 1; return 0;
    case 5: if (((u32)savedState->flagBytes[0] << 26) >> 31) return 1; return 0;
    }
    return 0;
}

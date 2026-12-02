#include "auction_data.h"

AuctionAssignmentGroupData *Auction_GetAssignmentGroupData(s32 idx)
{
    AuctionAssignmentGroupData *assignmentGroups = SystemData_GetTable(SYSTEM_DATA_AUCTION_ASSIGNMENT_GROUP);
    if (assignmentGroups == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 7) {
        idx = 7;
    }
    return &assignmentGroups[idx];
}

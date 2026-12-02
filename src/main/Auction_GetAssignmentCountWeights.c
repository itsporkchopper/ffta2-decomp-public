#include "auction_data.h"

AuctionByteRow *Auction_GetAssignmentCountWeights(s32 idx)
{
    AuctionByteRow *assignmentCountWeightRows = SystemData_GetTable(SYSTEM_DATA_AUCTION_ASSIGNMENT_COUNT_WEIGHTS);
    if (assignmentCountWeightRows == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 31) {
        idx = 31;
    }
    return &assignmentCountWeightRows[idx];
}

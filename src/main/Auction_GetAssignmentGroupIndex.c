#include "auction_data.h"
u32 Auction_GetAssignmentGroupIndex(u32 groupOrAssignmentSelector)
{
    s32 i = 0;
    goto cond;
body:
    {
        AuctionAssignmentGroupData *assignmentGroup = Auction_GetAssignmentGroupData(i);
        if (assignmentGroup->areaId != 0 && assignmentGroup->areaId == groupOrAssignmentSelector) return i;
        if (assignmentGroup->linkedAreaIds[0] != 0 && assignmentGroup->linkedAreaIds[0] == groupOrAssignmentSelector) return i;
        if (assignmentGroup->linkedAreaIds[1] != 0 && assignmentGroup->linkedAreaIds[1] == groupOrAssignmentSelector) return i;
        if (assignmentGroup->linkedAreaIds[2] != 0 && assignmentGroup->linkedAreaIds[2] == groupOrAssignmentSelector) return i;
        if (assignmentGroup->linkedAreaIds[3] != 0 && assignmentGroup->linkedAreaIds[3] == groupOrAssignmentSelector) return i;
        if (assignmentGroup->linkedAreaIds[4] != 0 && assignmentGroup->linkedAreaIds[4] == groupOrAssignmentSelector) return i;
    }
    i++;
cond:
    if (i < 8) goto body;
    return 0;
}

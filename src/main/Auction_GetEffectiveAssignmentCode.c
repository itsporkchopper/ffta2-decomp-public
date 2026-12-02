#include "types.h"
extern u32 SaveData_GetByteVariable(u32 variableIndex);
extern u32 Auction_GetAssignmentGroupIndex(u32 groupOrAssignmentSelector);
extern u32 Auction_GetAssignmentGroupFlagMaskOne(s32 assignmentGroupIndex);
extern u32 Auction_GetAssignmentGroupFlagMaskTwo(u32 assignmentGroupIndex);
u32 Auction_GetEffectiveAssignmentCode(u32 areaId)
{
    u32 assignmentGroupIndex = Auction_GetAssignmentGroupIndex(areaId);
    if (Auction_GetAssignmentGroupFlagMaskOne(assignmentGroupIndex) != 0 || Auction_GetAssignmentGroupFlagMaskTwo(assignmentGroupIndex) != 0) {
        return 0x20;
    }
    return SaveData_GetByteVariable((u16)(areaId + 0xa9));
}

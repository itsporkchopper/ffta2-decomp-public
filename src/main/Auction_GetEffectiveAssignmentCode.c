#include "types.h"
extern u32 SaveData_GetByteVariable(u32 a);
extern u32 Auction_GetAssignmentGroupIndex(void);
extern u32 Auction_GetAssignmentGroupFlagMaskOne(void);
extern u32 Auction_GetAssignmentGroupFlagMaskTwo(u32 a);
u32 Auction_GetEffectiveAssignmentCode(u32 a)
{
    u32 r = Auction_GetAssignmentGroupIndex();
    if (Auction_GetAssignmentGroupFlagMaskOne() != 0 || Auction_GetAssignmentGroupFlagMaskTwo(r) != 0) {
        return 0x20;
    }
    return SaveData_GetByteVariable((u16)(a + 0xa9));
}

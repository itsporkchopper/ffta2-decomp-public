#include "types.h"
extern u32 SaveData_GetByteVariable(u32 a);
extern u32 func_020e89b4(void);
extern u32 func_020e8a70(void);
extern u32 Auction_GetAssignmentGroupFlagMaskTwo(u32 a);
u32 Auction_GetEffectiveAssignmentCode(u32 a)
{
    u32 r = func_020e89b4();
    if (func_020e8a70() != 0 || Auction_GetAssignmentGroupFlagMaskTwo(r) != 0) {
        return 0x20;
    }
    return SaveData_GetByteVariable((u16)(a + 0xa9));
}

#include "types.h"
extern u8 *func_020e89a0(void);
u32 Auction_GetAssignmentGroupFlagMaskTwo(s32 i)
{
    u8 *p = func_020e89a0();
    if (i < 0) return 0;
    return (p + i)[0x6c] & 2;
}

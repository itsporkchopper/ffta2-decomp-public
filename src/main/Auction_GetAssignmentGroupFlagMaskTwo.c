#include "types.h"
extern u8 *Auction_GetSavedState(void);
u32 Auction_GetAssignmentGroupFlagMaskTwo(s32 i)
{
    u8 *p = Auction_GetSavedState();
    if (i < 0) return 0;
    return (p + i)[0x6c] & 2;
}

#include "types.h"
extern u32 SaveData_GetByteVariable(u32 a);
u32 Auction_GetAssignedBidder(u32 a)
{
    return SaveData_GetByteVariable((u16)(a + 0xa9));
}

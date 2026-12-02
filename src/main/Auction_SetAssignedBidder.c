#include "types.h"
extern u32 SaveData_SetByteVariable(u32 a, u32 value);
u32 Auction_SetAssignedBidder(u32 areaId, u32 bidderId)
{
    return SaveData_SetByteVariable((u16)(areaId + 0xa9), (u8)bidderId);
}

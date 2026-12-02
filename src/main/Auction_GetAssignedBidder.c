#include "types.h"
extern u32 SaveData_GetByteVariable(u32 variableIndex);
u32 Auction_GetAssignedBidder(u32 areaId)
{
    return SaveData_GetByteVariable((u16)(areaId + 0xa9));
}

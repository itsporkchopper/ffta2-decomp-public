#include "types.h"
extern u32 Rand_NextU32(u32);
extern u32 Unit_GetStockRecordItemAtIndex(u32, u32);
u32 Unit_GetRandomItemFromStockRecord(u32 a)
{
    u32 r = Rand_NextU32(0);
    return Unit_GetStockRecordItemAtIndex(a, r & 3);
}

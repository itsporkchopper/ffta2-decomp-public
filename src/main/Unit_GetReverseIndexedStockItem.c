#include "types.h"
extern u32 Unit_GetStockRecordItemAtIndex(u32, u32);
u32 Unit_GetReverseIndexedStockItem(s32 a)
{
    s32 v = 0x14 - a;
    return Unit_GetStockRecordItemAtIndex(v / 4 + 0x51, v & 3);
}

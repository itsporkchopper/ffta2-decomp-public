#include "types.h"
extern u32 Rand_NextU32(u32);
extern u32 func_020f0078(u32, u32);
u32 Unit_GetRandomItemFromStockRecord(u32 a)
{
    u32 r = Rand_NextU32(0);
    return func_020f0078(a, r & 3);
}

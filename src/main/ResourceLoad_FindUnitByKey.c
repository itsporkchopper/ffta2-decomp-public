#include "types.h"
extern u32 func_020e4ed4(u8 *o, u32 type, u32 key);

u32 ResourceLoad_FindUnitByKey(u8 *o, u32 k)
{
    return func_020e4ed4(o, 0xc, k);
}

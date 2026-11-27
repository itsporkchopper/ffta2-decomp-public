#include "types.h"
extern u32 ResourceLoad_GetPayloadByTypeAndKey(u8 *o, u32 type, u32 key);

u32 ResourceLoad_FindUnitByKey(u8 *o, u32 k)
{
    return ResourceLoad_GetPayloadByTypeAndKey(o, 0xc, k);
}

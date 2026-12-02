#include "types.h"
extern u32 ResourceLoad_GetPayloadByTypeAndKey(u8 *group, u32 type, u32 key);

u32 ResourceLoad_FindUnitByKey(u8 *group, u32 key)
{
    return ResourceLoad_GetPayloadByTypeAndKey(group, 0xc, key);
}

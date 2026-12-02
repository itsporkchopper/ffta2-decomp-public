#include "types.h"
extern u32 ResourceLoad_GetPayloadByTypeAndKey(u8 *group, u32 type, u32 key);

u32 ResourceLoad_GetStringTable(u8 *group, u32 k)
{
    return ResourceLoad_GetPayloadByTypeAndKey(group, 6, k);
}

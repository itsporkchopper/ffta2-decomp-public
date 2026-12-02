#include "types.h"
extern u32 ResourceLoad_GetPayloadByTypeAndKey(u8 *group, u32 type, u32 key);

u32 ResourceLoad_GetItemIconTexture(u8 *group)
{
    return ResourceLoad_GetPayloadByTypeAndKey(group, 0xb, 0);
}

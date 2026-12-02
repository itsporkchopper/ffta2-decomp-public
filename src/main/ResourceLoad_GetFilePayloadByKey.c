#include "types.h"
extern u32 ResourceLoad_GetPayloadByTypeAndKey(u8 *group, u32 type, u32 key);

u32 ResourceLoad_GetFilePayloadByKey(u8 *group, u32 key)
{
    u32 payload = ResourceLoad_GetPayloadByTypeAndKey(group, 0, key);
    if (payload != 0) return payload;
    return ResourceLoad_GetPayloadByTypeAndKey(group, 1, key);
}

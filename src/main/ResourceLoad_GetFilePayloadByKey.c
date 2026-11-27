#include "types.h"
extern u32 ResourceLoad_GetPayloadByTypeAndKey(u8 *o, u32 type, u32 key);

u32 ResourceLoad_GetFilePayloadByKey(u8 *o, u32 k)
{
    u32 r = ResourceLoad_GetPayloadByTypeAndKey(o, 0, k);
    if (r != 0) return r;
    return ResourceLoad_GetPayloadByTypeAndKey(o, 1, k);
}

#include "types.h"
extern u32 ResourceLoad_GetPayloadByTypeAndKey(u8 *o, u32 type, u32 key);

u32 func_020e524c(u8 *o)
{
    return ResourceLoad_GetPayloadByTypeAndKey(o, 0xb, 0);
}

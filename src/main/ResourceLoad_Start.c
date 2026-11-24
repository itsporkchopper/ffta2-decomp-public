#include "types.h"

extern u32 ResourceLoad_StartWithPayload(u32 a, u32 b, u32 c, u32 d);

u32 ResourceLoad_Start(u32 a, u32 b, u32 c)
{
    return ResourceLoad_StartWithPayload(a, b, c, 0);
}

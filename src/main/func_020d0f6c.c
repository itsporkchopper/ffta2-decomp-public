#include "types.h"
extern u32 EfxCommon_CreateInstanceHandle(u32, u32, u32);
u32 func_020d0f6c(u32 a, u32 b, u32 c)
{
    return EfxCommon_CreateInstanceHandle(a & 0xff, b, c);
}

#include "types.h"
extern u32 EfxCommon_StartCachedInstanceSequence(u32, u32);
u32 func_020d0f0c(u32 a, u32 b)
{
    return EfxCommon_StartCachedInstanceSequence(a, b & 0xff);
}

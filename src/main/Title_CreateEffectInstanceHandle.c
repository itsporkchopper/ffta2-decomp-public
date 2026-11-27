#include "types.h"
extern u32 EfxCommon_CreateInstanceHandle(u32, u32, u32);
u32 Title_CreateEffectInstanceHandle(u32 a, u32 b, u32 c)
{
    return EfxCommon_CreateInstanceHandle(a, b, c);
}

#include "types.h"
extern u32 EfxCommon_StartCachedInstanceSequence(u32, u32);
u32 EfxCommon_TryStartSequence(u32 a, u32 b)
{
    return EfxCommon_StartCachedInstanceSequence(a, b);
}

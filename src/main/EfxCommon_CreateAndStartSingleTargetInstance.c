#include "efx_common.h"

extern void EfxCommon_StartSequence(u32, u32);

u32 EfxCommon_CreateAndStartSingleTargetInstance(u32 a, ...)
{
    u32 r = EfxCommon_CreateInstance(1, &a, 1, 5);

    EfxCommon_StartSequence(r, 2);
    return r;
}

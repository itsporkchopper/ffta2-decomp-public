#include "efx_common.h"

u32 EfxCommon_CreateSingleTargetInstance(u32 unitSlotIndex, ...)
{
    return EfxCommon_CreateInstance(1, &unitSlotIndex, 1, 3);
}

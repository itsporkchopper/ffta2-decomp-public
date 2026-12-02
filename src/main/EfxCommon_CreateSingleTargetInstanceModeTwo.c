#include "efx_common.h"

u32 EfxCommon_CreateSingleTargetInstanceModeTwo(u32 a, ...)
{
    return EfxCommon_CreateInstance(1, &a, 1, 2);
}

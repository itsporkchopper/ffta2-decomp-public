#include "types.h"

extern u32 EfxCommon_CreateInstance(u32, void *, u32, u32);

u32 EfxCommon_CreateSingleTargetInstanceModeTwo(u32 a, ...)
{
    return EfxCommon_CreateInstance(1, &a, 1, 2);
}

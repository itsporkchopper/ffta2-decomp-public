#include "types.h"

extern u32 EfxCommon_CreateInstance(u32, void *, u32, u32);

u32 func_02021c9c(u32 a, ...)
{
    return EfxCommon_CreateInstance(1, &a, 1, 3);
}

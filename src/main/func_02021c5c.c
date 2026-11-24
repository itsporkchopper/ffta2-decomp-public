#include "types.h"

extern u32 EfxCommon_CreateInstance(u32, void *, u32, u32);
extern void EfxCommon_StartSequence(u32, u32);

u32 func_02021c5c(u32 a, ...)
{
    u32 r = EfxCommon_CreateInstance(1, &a, 1, 5);

    EfxCommon_StartSequence(r, 2);
    return r;
}

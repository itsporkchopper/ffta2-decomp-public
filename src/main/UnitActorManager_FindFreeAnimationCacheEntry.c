#include "types.h"
#pragma opt_strength_reduction off
void *UnitActorManager_FindFreeAnimationCacheEntry(u8 *o)
{
    u32 i = 0;
    goto cond;
body:
    if (*(u32 *)(o + 0x2380 + i * 0x14) == 0) return o + 0x2370 + i * 0x14;
    i++;
cond:
    if (i < 0x1c) goto body;
    return 0;
}
#pragma opt_strength_reduction reset

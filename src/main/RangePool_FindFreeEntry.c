#include "types.h"
typedef struct { u8 p0[8]; u32 entryCount; } RangePool;
#pragma opt_strength_reduction off
void *RangePool_FindFreeEntry(RangePool *pool)
{
    s32 i = 0;
    goto cond;
body:
    {
        u32 entryOffset = i * 0x18;
        if (*(u32 *)((u8 *)pool + entryOffset + 0x24) == 0)
            return (u8 *)pool + 0x10 + entryOffset;
        i++;
    }
cond:
    if (((volatile RangePool *)pool)->entryCount != 0) goto body;
    return 0;
}
#pragma opt_strength_reduction reset

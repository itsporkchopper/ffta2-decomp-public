#include "types.h"
typedef struct { u8 pad[0x10]; u32 f10; u8 pad2[4]; } E;
typedef struct { u8 pad[0x3520]; E a[0x2e]; } C;
#pragma opt_strength_reduction off
E *SpriteResource_FindFreeFrameTableEntry(C *cache)
{
    u32 i = 0;
    goto cond;
body:
    if (cache->a[i].f10 == 0) return &cache->a[i];
    i++;
cond:
    if (i < 0x2e) goto body;
    return 0;
}

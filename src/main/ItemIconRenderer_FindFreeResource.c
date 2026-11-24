#include "types.h"
typedef struct { u8 pad[8]; s32 referenceCount; u8 pad2[0x14]; } E;
#pragma opt_strength_reduction off
E *ItemIconRenderer_FindFreeResource(E *resources)
{
    u32 i = 0;
    goto cond;
body:
    if (resources[i].referenceCount == 0) return &resources[i];
    i++;
cond:
    if (i < 8) goto body;
    return 0;
}
#pragma opt_strength_reduction reset

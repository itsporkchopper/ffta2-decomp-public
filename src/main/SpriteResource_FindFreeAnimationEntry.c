#include "types.h"
typedef struct { u8 pad[0x10]; u32 animationData; u8 pad2[0x14]; } E;
#pragma opt_strength_reduction off
E *SpriteResource_FindFreeAnimationEntry(E *animationEntries)
{
    u32 i = 0;
    goto cond;
body:
    if (animationEntries[i].animationData == 0) return &animationEntries[i];
    i++;
cond:
    if (i < 0x64) goto body;
    return 0;
}

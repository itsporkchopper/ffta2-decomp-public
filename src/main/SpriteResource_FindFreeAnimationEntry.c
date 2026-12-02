#include "types.h"
typedef struct { u8 pad[0x10]; u32 animationData; u8 pad2[0x14]; } E;
#pragma opt_strength_reduction off
E *SpriteResource_FindFreeAnimationEntry(E *animationEntries)
{
    u32 animationEntryIndex = 0;
    goto cond;
body:
    if (animationEntries[animationEntryIndex].animationData == 0) return &animationEntries[animationEntryIndex];
    animationEntryIndex++;
cond:
    if (animationEntryIndex < 0x64) goto body;
    return 0;
}

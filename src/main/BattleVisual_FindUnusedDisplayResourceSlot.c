#include "types.h"

typedef struct { s32 f0, f4, referenceCount, resourceEntryIndex, textureHeapAddress; } DisplayResourceEntryView;
typedef struct { u8 pad[0x670]; DisplayResourceEntryView resourceEntries[3]; } S;

#pragma opt_strength_reduction off
DisplayResourceEntryView *BattleVisual_FindUnusedDisplayResourceSlot(S *displayContext)
{
    u32 i = 0;
    goto cond;
body:
    if (displayContext->resourceEntries[i].referenceCount <= 0) return &displayContext->resourceEntries[i];
    i++;
cond:
    if (i < 3) goto body;
    return 0;
}

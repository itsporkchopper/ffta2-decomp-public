#include "types.h"
typedef struct { u8 pad[0x100]; s32 pendingResources; u32 pad2; s32 pad3; s32 paletteAddress; } S;
BOOL ItemIconRenderer_AreLoadsComplete(S *renderer)
{
    if (renderer->paletteAddress != -1) {
        if (renderer->pendingResources == 0) return 1;
    }
    return 0;
}

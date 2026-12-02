#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_propagation off
#pragma opt_strength_reduction off
typedef struct SpriteEntryView { s8 active; u8 pad[9]; } SpriteEntryView;
typedef struct G { u8 pad[0x264]; SpriteEntryView spriteEntries[0x30]; } G;
extern G *gWorldMapMiniRuntimeState;

SpriteEntryView *WorldMapMini_FindFreeSpriteEntry(void)
{
    s32 i = 0;
    goto cond;
body:
    if (gWorldMapMiniRuntimeState->spriteEntries[i].active == 0) return &gWorldMapMiniRuntimeState->spriteEntries[i];
    i++;
cond:
    if (i < 0x30) goto body;
    return 0;
}

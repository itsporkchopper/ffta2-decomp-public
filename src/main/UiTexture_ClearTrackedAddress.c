#include "types.h"
#pragma opt_loop_invariants off
extern struct { s32 f0; s32 f4; s32 f8; s32 fc; } gUiTextureSharedPixelPoolOffset;
extern s32 gUiTextureSharedPixelPoolSlotsAndCount[];
void UiTexture_ClearTrackedAddress(s32 address)
{
    s32 i;
    if (address == -1) return;
    i = 0;
    goto cond;
body:
    if (address == gUiTextureSharedPixelPoolSlotsAndCount[i]) {
        gUiTextureSharedPixelPoolSlotsAndCount[i] = -1;
        return;
    }
    i++;
cond:
    if (i < gUiTextureSharedPixelPoolOffset.fc) goto body;
}

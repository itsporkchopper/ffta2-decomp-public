#include "types.h"
#pragma opt_loop_invariants off
extern struct { s32 f0; s32 f4; s32 f8; s32 fc; } gUiTextureSharedPixelPoolOffset;
extern s32 gUiTextureSharedPixelPoolSlotsAndCount[];
s32 UiTexture_ReserveSharedPixelPoolSlot(s32 a)
{
    s32 base; s32 i;
    if (a > 0x2400) return -1;
    base = gUiTextureSharedPixelPoolOffset.f0;
    if (base != -1) {
        i = 0;
        goto cond;
body:
        if (gUiTextureSharedPixelPoolSlotsAndCount[i] == -1) {
            gUiTextureSharedPixelPoolSlotsAndCount[i] = base + i * 9 * 0x400;
            return gUiTextureSharedPixelPoolSlotsAndCount[i];
        }
        i++;
cond:
        if (i < gUiTextureSharedPixelPoolOffset.fc) goto body;
    }
    return -1;
}

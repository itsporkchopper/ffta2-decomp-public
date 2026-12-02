#include "types.h"

#pragma push
#pragma opt_loop_invariants off
extern struct { s32 poolAddress; s32 f4; s32 f8; s32 slotCount; } gUiTextureSharedPixelPoolOffset;
extern s32 gUiTextureSharedPixelPoolSlotsAndCount[];
s32 UiTexture_ReserveSharedPixelPoolSlot(s32 requestedBytes)
{
    s32 poolAddress; s32 i;
    if (requestedBytes > 0x2400) return -1;
    poolAddress = gUiTextureSharedPixelPoolOffset.poolAddress;
    if (poolAddress != -1) {
        i = 0;
        goto cond;
body:
        if (gUiTextureSharedPixelPoolSlotsAndCount[i] == -1) {
            gUiTextureSharedPixelPoolSlotsAndCount[i] = poolAddress + i * 9 * 0x400;
            return gUiTextureSharedPixelPoolSlotsAndCount[i];
        }
        i++;
cond:
        if (i < gUiTextureSharedPixelPoolOffset.slotCount) goto body;
    }
    return -1;
}
#pragma pop

#pragma push
#pragma opt_loop_invariants off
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
    if (i < gUiTextureSharedPixelPoolOffset.slotCount) goto body;
}
#pragma pop

#include "types.h"

#pragma opt_strength_reduction off
extern u8 *gWorldMap;

u8 *WorldMap_AllocateEffectSlot(void)
{
    u8 *slotPool;
    s32 slotIndex, slotOffset;
    slotPool = gWorldMap + 0x2e0;
    slotIndex = 0;
    goto cond;
body:
    slotOffset = slotIndex * 0x58;
    if (*(s16 *)(slotPool + slotOffset) == 0) {
        *(s16 *)(slotPool + slotOffset) = 1;
        *(s32 *)(gWorldMap + slotOffset + 0x32c) = 0x1f;
        *(s32 *)(gWorldMap + slotOffset + 0x2ec) = 0;
        *(s32 *)(gWorldMap + slotOffset + 0x330) = 1;
        *(s32 *)(gWorldMap + slotOffset + 0x334) = 1;
        return gWorldMap + 0x2e0 + slotOffset;
    }
    slotIndex++;
cond:
    if (slotIndex < 0x20) goto body;
    return 0;
}

#include "world_map_state.h"

#pragma opt_strength_reduction off
extern WorldMapState *gWorldMap;

u8 *WorldMap_AllocateEffectSlot(void)
{
    u8 *slotPool;
    s32 slotIndex, slotOffset;
    slotPool = (u8 *)gWorldMap->effectSlots;
    slotIndex = 0;
    goto cond;
body:
    slotOffset = slotIndex * 0x58;
    if (((WorldMapEffectSlot *)(slotPool + slotOffset))->active == 0) {
        ((WorldMapEffectSlot *)(slotPool + slotOffset))->active = 1;
        ((WorldMapEffectSlot *)((u8 *)gWorldMap->effectSlots + slotOffset))->spriteAlphaMultiplier = 0x1f;
        ((WorldMapEffectSlot *)((u8 *)gWorldMap->effectSlots + slotOffset))->verticalOffset = 0;
        ((WorldMapEffectSlot *)((u8 *)gWorldMap->effectSlots + slotOffset))->playbackAndDrawingEnabled = 1;
        ((WorldMapEffectSlot *)((u8 *)gWorldMap->effectSlots + slotOffset))->horizontalScaleMultiplier = 1;
        return (u8 *)gWorldMap->effectSlots + slotOffset;
    }
    slotIndex++;
cond:
    if (slotIndex < 0x20) goto body;
    return 0;
}

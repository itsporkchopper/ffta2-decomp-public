#include "menu_graphics_unit_resource.h"
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
extern MenuGraphicsUnitAnimationSlot *MenuGraphics_FindOrEvictUnitResourceSlot();
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
MenuGraphicsUnitAnimationSlot *MenuGraphics_AcquireUnitResourceSlot(u32 key)
{
    s32 i = 0;
    MenuGraphicsUnitAnimationSlot *slot;
    u32 slotUnit;
    goto cond;
body:
    slotUnit = (u32)gMenuGraphicsUnitResourceState->animationSlots[i].unitKey;
    if (slotUnit == key) {
        gMenuGraphicsUnitResourceState->animationSlots[i].animationStepCounter = 0;
        gMenuGraphicsUnitResourceState->animationSlots[i].animationStepIndex = 0;
        return &gMenuGraphicsUnitResourceState->animationSlots[i];
    }
    i++;
cond:
    if (i < MENU_GRAPHICS_UNIT_ANIMATION_SLOT_COUNT) goto body;
    slot = MenuGraphics_FindOrEvictUnitResourceSlot();
    MI_CpuFill8(slot, 0, 0x520);
    slot->resourceLoadState = 1;
    slot->unitKey = (void *)key;
    slot->lastUseCounter = gMenuGraphicsUnitResourceState->animationUseCounter;
    gMenuGraphicsUnitResourceState->animationUseCounter++;
    return slot;
}

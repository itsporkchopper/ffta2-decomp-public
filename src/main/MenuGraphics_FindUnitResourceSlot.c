#include "menu_graphics_unit_resource.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
void *MenuGraphics_FindUnitResourceSlot(u32 key)
{
    u32 slotUnitKey;
    s32 i = 0;
    goto cond;
body:
    slotUnitKey = (u32)gMenuGraphicsUnitResourceState->animationSlots[i].unitKey;
    if (slotUnitKey == key) return &gMenuGraphicsUnitResourceState->animationSlots[i];
    i++;
cond:
    if (i < MENU_GRAPHICS_UNIT_ANIMATION_SLOT_COUNT) goto body;
    return 0;
}

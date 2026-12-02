#include "menu_graphics_unit_resource.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
extern void MenuGraphics_ResetUnitResourceSlot(MenuGraphicsUnitAnimationSlot *slot);
MenuGraphicsUnitAnimationSlot *MenuGraphics_FindOrEvictUnitResourceSlot(s32 unused, s32 evictionIndex)
{
    s32 i;
    u32 oldestUseCounter;
    oldestUseCounter = 0xffffffff;
    i = 0;
    goto c1;
b1:
    if (gMenuGraphicsUnitResourceState->animationSlots[i].resourceLoadState == 0) return &gMenuGraphicsUnitResourceState->animationSlots[i];
    i++;
c1:
    if (i < MENU_GRAPHICS_UNIT_ANIMATION_SLOT_COUNT) goto b1;
    i = 0;
    goto c2;
b2:
    if (gMenuGraphicsUnitResourceState->animationSlots[i].lastUseCounter < oldestUseCounter) {
        evictionIndex = i;
        oldestUseCounter = gMenuGraphicsUnitResourceState->animationSlots[i].lastUseCounter;
    }
    i++;
c2:
    if (i < MENU_GRAPHICS_UNIT_ANIMATION_SLOT_COUNT) goto b2;
    MenuGraphics_ResetUnitResourceSlot(&gMenuGraphicsUnitResourceState->animationSlots[evictionIndex]);
    return &gMenuGraphicsUnitResourceState->animationSlots[evictionIndex];
}

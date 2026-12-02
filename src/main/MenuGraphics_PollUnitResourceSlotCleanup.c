#include "menu_graphics_unit_strip_storage.h"
#include "menu_graphics_unit_resource_io.h"
#include "menu_graphics_unit_resource.h"
extern struct { u8 pad[0x14]; s32 subDisplayState; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern u32 *MenuGraphics_FindUnitResourceSlot(u32);
extern void Mem_FreeThunk(u32);
extern void MI_CpuFill8(void *, s32, s32);
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
s32 MenuGraphics_PollUnitResourceSlotCleanup(u32 unit) {
    u32 *matchingSlot;
    s32 i;
    if (gMenuGraphicsUnitResourceState == 0) return 0;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 10) return 0;
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState != 1) return 0;
    matchingSlot = MenuGraphics_FindUnitResourceSlot(unit);
    if (matchingSlot != 0) {
        if (*matchingSlot != 2 && *matchingSlot != 1) goto cont;
        return 0;
    }
cont:
    i = 0;
    goto cond;
body:
    {
        MenuGraphicsUnitAnimationSlot *slot = &gMenuGraphicsUnitResourceState->animationSlots[i];
        if (slot->resourceLoadState != 2 && slot->resourceLoadState != 1) goto skip;
        {
            if (slot->readBuffer != 0) {
                if (MenuGraphics_PollUnitResourceRead(&slot->fileEntry, 0, 0, slot->readBuffer) != 0) {
                    Mem_FreeThunk((u32)slot->readBuffer);
                    slot->readBuffer = 0;
                }
                MI_CpuFill8(slot, 0, 0x520);
                return 0;
            }
        }
    }
skip:
    i++;
cond:
    if (i < MENU_GRAPHICS_UNIT_ANIMATION_SLOT_COUNT) goto body;
    return 1;
}

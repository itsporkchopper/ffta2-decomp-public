#include "menu_graphics_unit_strip_storage.h"
#include "menu_graphics_unit_resource_io.h"
#include "menu_graphics_unit_resource.h"

extern void *MenuGraphics_FindUnitResourceSlot(u32 key);
extern void MenuGraphics_ResetUnitResourceSlot(MenuGraphicsUnitAnimationSlot *slot);
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void MenuGraphics_RefreshUnitResourceAndStatusIcons(u32 unit) {
    s32 i;
    i = 0;
    goto cond;
body:
    {
        MenuGraphicsUnitResourceEntry *resourceEntry = &gMenuGraphicsUnitResourceState->resources.unitResourceEntries[i];
        if (unit == (u32)resourceEntry->unitKey && resourceEntry->unitKey != 0) {
            if (resourceEntry->fileEntry == 0 && resourceEntry->readBuffer == 0) {
                resourceEntry->readBuffer = MenuGraphics_BeginUnitResourceRead((void *)unit, &resourceEntry->fileEntry, &resourceEntry->readByteCount, 0);
                {
                    MenuGraphicsUnitAnimationSlot *slot = MenuGraphics_FindUnitResourceSlot(unit);
                    if (slot != 0) MenuGraphics_ResetUnitResourceSlot(slot);
                }
            }
            goto second;
        }
    }
    i++;
cond:
    if (i < 0x18) goto body;
second:
    i = 0;
    goto cond2;
body2:
    {
        MenuGraphicsUnitStripSlot *stripSlot = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[i];
    if ((u32)stripSlot->unit == unit) {
        MenuGraphics_RebuildUnitStatusIconSelection(&stripSlot->statusIcons, stripSlot->unit);
        return;
    }
    }
    i++;
cond2:
    if (i < 9) goto body2;
}

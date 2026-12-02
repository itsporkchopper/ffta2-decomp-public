#include "menu_graphics_unit_strip_storage.h"
#include "menu_graphics_unit_resource_io.h"
#include "menu_graphics_unit_resource.h"

extern void *MenuGraphics_FindUnitResourceSlot(u32 key);
extern void MenuGraphics_ResetUnitResourceSlot(MenuGraphicsUnitAnimationSlot *slot);
extern void MenuGraphics_RebuildStripStatusIconSelections(void);
extern void MenuGraphics_RebuildUnitPropertyIconStates(u32, s32);
#pragma opt_strength_reduction off
void MenuGraphics_ReloadCachedUnitResources(void) {
    s32 i;
    if (gMenuGraphicsUnitResourceState == 0) return;
    i = 0;
    goto cond;
body:
    {
        MenuGraphicsUnitResourceEntry *resourceEntry = &gMenuGraphicsUnitResourceState->resources.unitResourceEntries[i];
        if (resourceEntry->unitKey != 0 && resourceEntry->fileEntry == 0 && resourceEntry->readBuffer == 0) {
            resourceEntry->readBuffer = MenuGraphics_BeginUnitResourceRead(resourceEntry->unitKey, &resourceEntry->fileEntry, &resourceEntry->readByteCount, 0);
            {
                MenuGraphicsUnitAnimationSlot *slot = MenuGraphics_FindUnitResourceSlot((u32)resourceEntry->unitKey);
                if (slot != 0) MenuGraphics_ResetUnitResourceSlot(slot);
            }
        }
    }
    i++;
cond:
    if (i < 0x18) goto body;
    MenuGraphics_RebuildStripStatusIconSelections();
    MenuGraphics_RebuildUnitPropertyIconStates(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[MENU_GRAPHICS_UNIT_STRIP_CENTER_SLOT].unit, 1);
}

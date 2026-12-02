#include "menu_graphics_unit_strip_storage.h"
#pragma opt_strength_reduction off
void MenuGraphics_RebuildStripStatusIconSelections(void) {
    s32 i;
    i = 0;
    goto cond;
body:
    MenuGraphics_RebuildUnitStatusIconSelection(&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[i].statusIcons, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[i].unit);
    i++;
cond:
    if (i < 9) goto body;
}

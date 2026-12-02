#include "menu_graphics_unit_resource.h"

#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
s32 MenuGraphics_IsUnitStripExitMarkedOrAbsent(u32 unitKey) {
    s32 i;
    i = 0;
    goto cond;
body:
    {
        MenuGraphicsUnitResourceEntry *resourceEntry = &gMenuGraphicsUnitResourceState->resources.unitResourceEntries[i];
        if ((u32)resourceEntry->unitKey == unitKey) {
            return resourceEntry->resourceFlags.bits.exitMarked == 1;
        }
    }
    i++;
cond:
    if (i < 0x18) goto body;
    return 1;
}

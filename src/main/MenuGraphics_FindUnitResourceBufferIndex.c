#include "menu_graphics_unit_resource.h"

#pragma opt_loop_invariants off
u32 MenuGraphics_FindUnitResourceBufferIndex(void *unitKey)
{
    u8 i;
    if (unitKey == 0) return 0;
    i = 0;
    goto cond;
body:
    if (gMenuGraphicsUnitResourceState->resources.unitResourceEntries[i].unitKey == unitKey) return i;
    i++;
cond:
    if (i < 0x18) goto body;
    return 0;
}

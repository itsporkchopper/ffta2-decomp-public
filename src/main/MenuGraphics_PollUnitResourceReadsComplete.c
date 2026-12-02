#include "menu_graphics_unit_resource.h"

extern s32 MenuGraphics_PollCachedUnitResourceLoads(void);
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 MenuGraphics_PollUnitResourceReadsComplete(void) {
    s32 i;
    if (MenuGraphics_PollCachedUnitResourceLoads() == 0) return 0;
    i = 0;
    goto cond;
body:
    {
        MenuGraphicsUnitResourceEntry *resourceEntry = &gMenuGraphicsUnitResourceState->resources.unitResourceEntries[i];
        if (resourceEntry->unitKey != 0 && resourceEntry->fileEntry != 0) return 0;
    }
    i++;
cond:
    if (i < 0x18) goto body;
    return 1;
}

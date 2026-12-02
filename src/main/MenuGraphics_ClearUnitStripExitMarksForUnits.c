#include "menu_graphics_unit_resource.h"

#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
extern struct { u8 pad[0x14]; s32 subDisplayState; } gMenuGraphicsSubDisplayTransitionOffsetX;
void MenuGraphics_ClearUnitStripExitMarksForUnits(u32 *list, s32 unitCount) {
    s32 j;
    s32 i;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 6 || gMenuGraphicsUnitResourceState == 0) return;
    i = 0;
    goto cond;
body:
    {
        u32 unitKey = list[i];
        j = 0;
        goto cond2;
    body2:
        {
            MenuGraphicsUnitResourceEntry *resourceEntry = &gMenuGraphicsUnitResourceState->resources.unitResourceEntries[j];
            if ((u32)resourceEntry->unitKey == unitKey) {
                resourceEntry->resourceFlags.bits.exitMarked = 0;
                goto next;
            }
        }
        j++;
    cond2:
        if (j < 0x18) goto body2;
    }
next:
    i++;
cond:
    if (i < unitCount) goto body;
}

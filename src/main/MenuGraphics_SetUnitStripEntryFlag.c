#include "menu_graphics_unit_strip_storage.h"
#pragma opt_loop_invariants off
void MenuGraphics_SetUnitStripEntryFlag(u32 unit, s32 markValue) {
    s32 entryIndex;
    u32 entryUnit;
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode == 0) return;
    entryIndex = 0;
    goto cond;
body:
    entryUnit = gMenuGraphicsCollectedUnitStripUnits[entryIndex];
    if (entryUnit == unit) {
        switch (markValue) {
        default: gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.flags[entryIndex].marked = 1; break;
        case 0: gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.flags[entryIndex].marked = 0;
        }
        return;
    }
    entryIndex++;
cond:
    if (entryIndex < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount) goto body;
}

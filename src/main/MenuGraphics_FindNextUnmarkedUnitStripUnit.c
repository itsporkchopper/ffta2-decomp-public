#include "menu_graphics_unit_strip_storage.h"
#pragma opt_loop_invariants off
extern u32 ClanPub_HasValueInOtherEntries(u32);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
u32 MenuGraphics_FindNextUnmarkedUnitStripUnit(void) {
    s32 entryIndex;
    s32 selectedUnitSeen;
    s32 candidateUnit;
    selectedUnitSeen = 0;
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode == 1) {
        entryIndex = 0;
        goto c1;
    b1:
        candidateUnit = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.units[entryIndex];
        if (candidateUnit == gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[MENU_GRAPHICS_UNIT_STRIP_CENTER_SLOT].unit) {
            selectedUnitSeen = 1;
            goto n1;
        }
        if (selectedUnitSeen != 0) {
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.flags[entryIndex].marked == 0) return gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.units[entryIndex];
        }
    n1:
        entryIndex++;
    c1:
        if (entryIndex < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount) goto b1;
        entryIndex = 0;
        goto c2;
    b2:
        candidateUnit = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.units[entryIndex];
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.flags[entryIndex].marked == 0) return candidateUnit;
        entryIndex++;
    c2:
        if (entryIndex < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount) goto b2;
        candidateUnit = 0;
        goto done;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode == 2) {
        entryIndex = 0;
        goto c3;
    b3:
        candidateUnit = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.units[entryIndex];
        if (candidateUnit == gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[MENU_GRAPHICS_UNIT_STRIP_CENTER_SLOT].unit) {
            selectedUnitSeen = 1;
            goto n3;
        }
        if (selectedUnitSeen != 0) {
            if (ClanPub_HasValueInOtherEntries(candidateUnit) == 0) {
                if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.flags[entryIndex].marked == 0) return candidateUnit;
            }
        }
    n3:
        entryIndex++;
    c3:
        if (entryIndex < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount) goto b3;
        entryIndex = 0;
        goto c4;
    b4:
        candidateUnit = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.units[entryIndex];
        if (ClanPub_HasValueInOtherEntries(candidateUnit) == 0) {
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.flags[entryIndex].marked == 0) return candidateUnit;
        }
        entryIndex++;
    c4:
        if (entryIndex < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount) goto b4;
    }
done:
    return 0;
}

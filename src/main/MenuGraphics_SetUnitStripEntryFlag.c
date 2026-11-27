#include "types.h"
extern struct { u8 pad[0x6d6]; u8 stripDisplayMode; u8 pad2[0x76c - 0x6d7]; u8 collectedUnitCount; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern u32 gMenuGraphicsCollectedUnitStripUnits[];
extern struct { u8 marked : 1; } gMenuGraphicsCollectedUnitStripEntryFlagBytes[];
#pragma opt_loop_invariants off
void MenuGraphics_SetUnitStripEntryFlag(u32 unit, s32 markValue) {
    s32 entryIndex;
    u32 entryUnit;
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode == 0) return;
    entryIndex = 0;
    goto cond;
body:
    entryUnit = gMenuGraphicsCollectedUnitStripUnits[entryIndex];
    if (entryUnit == unit) {
        switch (markValue) {
        default: gMenuGraphicsCollectedUnitStripEntryFlagBytes[entryIndex].marked = 1; break;
        case 0: gMenuGraphicsCollectedUnitStripEntryFlagBytes[entryIndex].marked = 0;
        }
        return;
    }
    entryIndex++;
cond:
    if (entryIndex < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount) goto body;
}

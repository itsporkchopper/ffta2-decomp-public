#include "types.h"
#pragma opt_loop_invariants off
typedef struct { u8 marked : 1; } MenuGraphicsCollectedUnitStripEntryFlagByteView;
extern struct { u8 pad[0xc0]; u32 selectedUnit; u8 pad2[0x6d6 - 0xc4]; u8 stripDisplayMode; u8 pad3[0x76c - 0x6d7]; u8 collectedUnitCount; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern u32 gMenuGraphicsCollectedUnitStripUnits[];
extern MenuGraphicsCollectedUnitStripEntryFlagByteView gMenuGraphicsCollectedUnitStripEntryFlagBytes[];
extern u32 ClanPub_HasValueInOtherEntries(u32);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
u32 MenuGraphics_FindNextUnmarkedUnitStripUnit(void) {
    s32 entryIndex;
    s32 selectedUnitSeen;
    s32 candidateUnit;
    selectedUnitSeen = 0;
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode == 1) {
        entryIndex = 0;
        goto c1;
    b1:
        candidateUnit = gMenuGraphicsCollectedUnitStripUnits[entryIndex];
        if (candidateUnit == gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedUnit) {
            selectedUnitSeen = 1;
            goto n1;
        }
        if (selectedUnitSeen != 0) {
            if (gMenuGraphicsCollectedUnitStripEntryFlagBytes[entryIndex].marked == 0) return gMenuGraphicsCollectedUnitStripUnits[entryIndex];
        }
    n1:
        entryIndex++;
    c1:
        if (entryIndex < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount) goto b1;
        entryIndex = 0;
        goto c2;
    b2:
        candidateUnit = gMenuGraphicsCollectedUnitStripUnits[entryIndex];
        if (gMenuGraphicsCollectedUnitStripEntryFlagBytes[entryIndex].marked == 0) return candidateUnit;
        entryIndex++;
    c2:
        if (entryIndex < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount) goto b2;
        candidateUnit = 0;
        goto done;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode == 2) {
        entryIndex = 0;
        goto c3;
    b3:
        candidateUnit = gMenuGraphicsCollectedUnitStripUnits[entryIndex];
        if (candidateUnit == gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedUnit) {
            selectedUnitSeen = 1;
            goto n3;
        }
        if (selectedUnitSeen != 0) {
            if (ClanPub_HasValueInOtherEntries(candidateUnit) == 0) {
                if (gMenuGraphicsCollectedUnitStripEntryFlagBytes[entryIndex].marked == 0) return candidateUnit;
            }
        }
    n3:
        entryIndex++;
    c3:
        if (entryIndex < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount) goto b3;
        entryIndex = 0;
        goto c4;
    b4:
        candidateUnit = gMenuGraphicsCollectedUnitStripUnits[entryIndex];
        if (ClanPub_HasValueInOtherEntries(candidateUnit) == 0) {
            if (gMenuGraphicsCollectedUnitStripEntryFlagBytes[entryIndex].marked == 0) return candidateUnit;
        }
        entryIndex++;
    c4:
        if (entryIndex < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount) goto b4;
    }
done:
    return 0;
}

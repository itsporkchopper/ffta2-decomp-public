#include "types.h"
typedef struct { u8 p[0x76c]; u8 collectedUnitCount; } MenuGraphicsCollectedUnitCountAccessView;
extern MenuGraphicsCollectedUnitCountAccessView gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern void *gMenuGraphicsCollectedUnitStripUnits[];
typedef struct { u8 marked : 1; } MenuGraphicsCollectedUnitFlagByteView;
extern MenuGraphicsCollectedUnitFlagByteView gMenuGraphicsCollectedUnitStripEntryFlagBytes[];
#pragma opt_common_subs off
#pragma opt_loop_invariants off
s32 MenuGraphics_IsUnitStripEntryFlagSet(void *unit)
{
    s32 entryIndex = 0;
    goto cond;
body:
    if (gMenuGraphicsCollectedUnitStripUnits[entryIndex] == unit) return gMenuGraphicsCollectedUnitStripEntryFlagBytes[entryIndex].marked == 1;
    entryIndex++;
cond:
    if (entryIndex < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collectedUnitCount) goto body;
    return 0;
}

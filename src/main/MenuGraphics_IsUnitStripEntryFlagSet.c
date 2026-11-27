#include "types.h"
typedef struct { u8 p[0x76c]; u8 n; } G;
extern G gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern void *gMenuGraphicsCollectedUnitStripUnits[];
typedef struct { u8 f : 1; } F;
extern F gMenuGraphicsCollectedUnitStripEntryFlagBytes[];
#pragma opt_common_subs off
#pragma opt_loop_invariants off
s32 MenuGraphics_IsUnitStripEntryFlagSet(void *key)
{
    s32 i = 0;
    goto cond;
body:
    if (gMenuGraphicsCollectedUnitStripUnits[i] == key) return gMenuGraphicsCollectedUnitStripEntryFlagBytes[i].f == 1;
    i++;
cond:
    if (i < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.n) goto body;
    return 0;
}

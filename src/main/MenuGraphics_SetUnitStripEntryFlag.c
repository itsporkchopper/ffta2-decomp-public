#include "types.h"
extern struct { u8 pad[0x6d6]; u8 f6d6; u8 pad2[0x76c - 0x6d7]; u8 f76c; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern u32 gMenuGraphicsCollectedUnitStripUnits[];
extern struct { u8 b0 : 1; } gMenuGraphicsCollectedUnitStripEntryFlagBytes[];
#pragma opt_loop_invariants off
void MenuGraphics_SetUnitStripEntryFlag(u32 a, s32 b) {
    s32 i;
    u32 v;
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6d6 == 0) return;
    i = 0;
    goto cond;
body:
    v = gMenuGraphicsCollectedUnitStripUnits[i];
    if (v == a) {
        switch (b) {
        default: gMenuGraphicsCollectedUnitStripEntryFlagBytes[i].b0 = 1; break;
        case 0: gMenuGraphicsCollectedUnitStripEntryFlagBytes[i].b0 = 0;
        }
        return;
    }
    i++;
cond:
    if (i < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f76c) goto body;
}

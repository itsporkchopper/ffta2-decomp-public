#include "types.h"
typedef struct { u32 f0; u8 pad[0xc]; u8 f10[0x20]; } Slot;
extern Slot gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix[];
extern void MenuGraphics_RebuildUnitStatusIconSelection(void *, u32);
#pragma opt_strength_reduction off
void MenuGraphics_RebuildStripStatusIconSelections(void) {
    s32 i;
    i = 0;
    goto cond;
body:
    MenuGraphics_RebuildUnitStatusIconSelection(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix[i].f10, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix[i].f0);
    i++;
cond:
    if (i < 9) goto body;
}

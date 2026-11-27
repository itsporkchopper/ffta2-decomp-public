#include "types.h"
typedef struct { u32 f0; u8 pad[0xc]; u8 f10[0x20]; } Slot;
extern Slot data_02130510[];
extern void MenuGraphics_RebuildUnitStatusIconSelection(void *, u32);
#pragma opt_strength_reduction off
void MenuGraphics_RebuildStripStatusIconSelections(void) {
    s32 i;
    i = 0;
    goto cond;
body:
    MenuGraphics_RebuildUnitStatusIconSelection(data_02130510[i].f10, data_02130510[i].f0);
    i++;
cond:
    if (i < 9) goto body;
}

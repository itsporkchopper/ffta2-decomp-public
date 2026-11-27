#include "types.h"
extern struct { u8 pad[0x76e]; u8 f76e; } data_02130510;
extern u8 gMenuGraphicsFirstUnitPreviewState[];
extern void MI_CpuFill8(void *, s32, s32);
void MenuGraphics_ClearUnitPreviewEntries(void) {
    data_02130510.f76e = 0;
    MI_CpuFill8(gMenuGraphicsFirstUnitPreviewState, 0, 0xf0);
}

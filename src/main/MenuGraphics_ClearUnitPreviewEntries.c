#include "menu_graphics_unit_strip_storage.h"
extern void MI_CpuFill8(void *, s32, s32);
void MenuGraphics_ClearUnitPreviewEntries(void) {
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewCount = 0;
    MI_CpuFill8(gMenuGraphicsFirstUnitPreviewState, 0, sizeof(MenuGraphicsUnitPreviewState[MENU_GRAPHICS_UNIT_PREVIEW_COUNT]));
}

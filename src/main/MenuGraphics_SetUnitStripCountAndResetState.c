#include "menu_graphics_unit_strip_storage.h"
#pragma opt_propagation off
extern void MenuGraphics_RefreshUnitStripFlagBits(void);
void MenuGraphics_SetUnitStripCountAndResetState(u8 stripEntryCount) {
    u8 t = 0xc0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.marker.markerEntryCount = stripEntryCount;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.marker.markerY = 0xc8;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.marker.markerTargetY = t;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.marker.markerYStep = t - 0xc1;
    MenuGraphics_RefreshUnitStripFlagBits();
}

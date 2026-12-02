#include "menu_graphics_unit_strip_storage.h"
void MenuGraphics_BeginUnitStripMarkerDrop(void) {
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.marker.markerY = 0xc0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.marker.markerTargetY = 0xc8;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.marker.markerYStep = 1;
}

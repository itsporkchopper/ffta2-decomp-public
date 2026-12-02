#include "menu_graphics_unit_strip_storage.h"
s32 MenuGraphics_GetUnitStripUnitByWrappedIndex(s32 a) {
    return gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.units[a % gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.collectedUnitCount];
}

#include "menu_graphics_unit_strip_storage.h"
#include "types.h"
BOOL MenuGraphics_IsUnitStripScrollDisplayEnabled(void) {
    return (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.scrollIndicatorsEnabled * gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.stripScrollingEnabled) != 0;
}

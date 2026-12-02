#include "menu_graphics_unit_strip_storage.h"
#include "types.h"
void MenuGraphics_SetUnitStripScrollingEnabled(s32 enabled) {
    if (enabled != 0) {
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.stripScrollingEnabled = 1;
        return;
    }
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.stripScrollingEnabled = 0;
}

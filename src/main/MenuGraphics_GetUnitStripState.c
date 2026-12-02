#include "menu_graphics_unit_strip_storage.h"

s32 MenuGraphics_GetUnitStripState(void) {
    return gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.stripState;
}

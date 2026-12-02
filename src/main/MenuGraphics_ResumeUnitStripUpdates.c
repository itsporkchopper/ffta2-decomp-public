#include "menu_graphics_unit_strip_storage.h"
#include "types.h"
extern void MenuGraphics_EnableUnitAnimationAdvance(void);
void MenuGraphics_ResumeUnitStripUpdates(void) {
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.stripUpdatesSuspended = 0;
    MenuGraphics_EnableUnitAnimationAdvance();
}

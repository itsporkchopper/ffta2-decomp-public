#include "menu_graphics_unit_strip_storage.h"
#include "types.h"
extern void MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers(void);
void MenuGraphics_SuspendUnitStripUpdates(void) {
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.stripUpdatesSuspended = 1;
    MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
}

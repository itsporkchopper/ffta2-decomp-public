#include "menu_graphics_unit_strip_storage.h"
#include "types.h"
BOOL MenuGraphics_IsUnitPreviewPresentationInactive(void)
{
    return gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.unitPreviewPresentationActive == 0;
}

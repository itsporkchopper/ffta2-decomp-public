#include "menu_graphics_unit_strip_storage.h"
#include "menu_graphics_sub_display_transition.h"
extern void MenuGraphics_DrawAndAdvanceSubDisplayTransitions(void);

void MenuGraphics_DrawSharedSubDisplay(void)
{
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.stripUpdatesSuspended == 1 && gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.unitPreviewPresentationActive == 0) {
        if (MENU_GRAPHICS_SUB_DISPLAY_TRANSITION_CONTROL.subDisplayState != 9) return;
    }
    if ((u32)(MENU_GRAPHICS_SUB_DISPLAY_TRANSITION_CONTROL.subDisplayState - 10) <= 1) return;
    MenuGraphics_DrawAndAdvanceSubDisplayTransitions();
}

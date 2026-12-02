#include "menu_graphics_sub_display_transition.h"
s32 MenuGraphics_PollLowerSubDisplayTextTransition(void)
{
    if (MENU_GRAPHICS_SUB_DISPLAY_TRANSITION_CONTROL.lowerTextTransitionPending == 0) {
        return 0;
    }
    if (MENU_GRAPHICS_SUB_DISPLAY_TRANSITION_CONTROL.subDisplayState == 4) {
        return 1;
    }
    MENU_GRAPHICS_SUB_DISPLAY_TRANSITION_CONTROL.lowerTextTransitionPending = 0;
    return 2;
}

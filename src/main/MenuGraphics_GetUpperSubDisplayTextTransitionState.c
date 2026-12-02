#include "menu_graphics_sub_display_text.h"
#include "menu_graphics_sub_display_transition.h"
extern s32 Obj_GetTileTextSubBgLayer(u32);
s32 MenuGraphics_GetUpperSubDisplayTextTransitionState(void)
{
    switch (MENU_GRAPHICS_SUB_DISPLAY_TRANSITION_CONTROL.subDisplayState) {
    case 0:
    case 1:
        return 0;
    case 2:
    case 3:
        if (Obj_GetTileTextSubBgLayer(gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId) == 1) {
            return 2;
        }
        return 1;
    default:
        return 2;
    }
}

#include "menu_graphics_sub_display_transition.h"
extern void Bg_SetSubScroll(s32, s32, s32);
extern void MenuGraphics_CreateUpperSubDisplayText(s32, u32);
extern void MenuGraphics_UploadUpperSubDisplayTextTilemap(void);
void MenuGraphics_StartUpperSubDisplayTextTransition(u32 a)
{
    s32 r = 1;
    if (MENU_GRAPHICS_SUB_DISPLAY_TRANSITION_CONTROL.subDisplayState != 0xc) {
        r = 2;
        MENU_GRAPHICS_SUB_DISPLAY_TRANSITION_CONTROL.subDisplayState = r;
        Bg_SetSubScroll(r, 0x100, 0xc0);
    }
    gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX = 0x28;
    gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY = 0;
    MenuGraphics_CreateUpperSubDisplayText(r, a);
    if (MENU_GRAPHICS_SUB_DISPLAY_TRANSITION_CONTROL.subDisplayState == 0xc) {
        MenuGraphics_UploadUpperSubDisplayTextTilemap();
    }
}

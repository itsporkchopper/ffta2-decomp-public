#include "menu_graphics_sub_display_transition.h"
extern void Bg_SetSubScroll(s32, s32, s32);
extern void MenuGraphics_CreateSubDisplayMessageText(s32, u32);
void MenuGraphics_StartSubDisplayMessageTransition(u32 messageId)
{
    s32 bgIndex = 1;
    if (MENU_GRAPHICS_SUB_DISPLAY_TRANSITION_CONTROL.sharedSubDisplaySetupRequested != 0) {
        MenuGraphics_CreateSubDisplayMessageText(bgIndex, messageId);
        return;
    }
    if (MENU_GRAPHICS_SUB_DISPLAY_TRANSITION_CONTROL.subDisplayState != 0xc) {
        MENU_GRAPHICS_SUB_DISPLAY_TRANSITION_CONTROL.subDisplayState = 1;
        bgIndex = 2;
        Bg_SetSubScroll(bgIndex, 0x100, 0xc0);
    }
    gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX = 0;
    gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY = -0x20;
    MenuGraphics_CreateSubDisplayMessageText(bgIndex, 0);
}

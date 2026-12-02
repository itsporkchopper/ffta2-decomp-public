#include "menu_graphics_sub_display_transition.h"
extern s32 MenuGraphics_PollShutdownAfterFade(void);
extern void MenuGraphics_SetSubScreenLayoutResetPending(s32);
extern void MenuGraphics_StartSceneTask(void);
s32 MenuGraphics_FinishSubDisplayShutdownAndStartSceneTask(void) {
    if (MenuGraphics_PollShutdownAfterFade() == 0) {
        return 0;
    }
    MenuGraphics_SetSubScreenLayoutResetPending(1);
    MenuGraphics_StartSceneTask();
    MENU_GRAPHICS_SUB_DISPLAY_TRANSITION_CONTROL.sharedSubDisplaySetupRequested = 0;
    return 1;
}

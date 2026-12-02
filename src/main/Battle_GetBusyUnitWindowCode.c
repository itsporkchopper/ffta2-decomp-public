#include "types.h"
extern s32 UiWindow_GetSharedMessageWindowState(s32 windowId);
extern s32 UiWindow_GetFixedPointValueState(void);
u32 Battle_GetBusyUnitWindowCode(void)
{
    u32 r = 0;
    s32 windowState;
    windowState = UiWindow_GetSharedMessageWindowState(r);
    if (windowState != 6 && windowState != 0 && windowState != 4) r = 1;
    windowState = UiWindow_GetSharedMessageWindowState(1);
    if (windowState != 6 && windowState != 0 && windowState != 4) r = 2;
    windowState = UiWindow_GetFixedPointValueState();
    if (windowState != 6 && windowState != 0 && windowState != 4) r = 4;
    return r;
}

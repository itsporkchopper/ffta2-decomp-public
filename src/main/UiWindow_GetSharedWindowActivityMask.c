#include "types.h"
extern s32 UiWindow_GetSharedMessageWindowState(s32 windowId);
extern s32 UiWindow_GetFixedPointValueState(void);
u8 UiWindow_GetSharedWindowActivityMask(void)
{
    u8 r = 0;
    s32 v;
    v = UiWindow_GetSharedMessageWindowState(r);
    if (v != 6 && v != 0) r |= 1;
    v = UiWindow_GetSharedMessageWindowState(1);
    if (v != 6 && v != 0) r |= 2;
    v = UiWindow_GetFixedPointValueState();
    if (v != 6 && v != 0) r |= 4;
    return r;
}

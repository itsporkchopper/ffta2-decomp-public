#include "types.h"
extern s32 UiWindow_GetSharedMessageWindowState(s32 a);
extern s32 func_020e0934(void);
u32 Battle_GetBusyUnitWindowCode(void)
{
    u32 r = 0;
    s32 v;
    v = UiWindow_GetSharedMessageWindowState(r);
    if (v != 6 && v != 0 && v != 4) r = 1;
    v = UiWindow_GetSharedMessageWindowState(1);
    if (v != 6 && v != 0 && v != 4) r = 2;
    v = func_020e0934();
    if (v != 6 && v != 0 && v != 4) r = 4;
    return r;
}

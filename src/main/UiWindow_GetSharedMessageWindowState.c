#include "types.h"

extern u8 *UiWindow_FindActiveSharedMessageWindow(void);

s32 UiWindow_GetSharedMessageWindowState(s32 a)
{
    u8 *p = UiWindow_FindActiveSharedMessageWindow();

    if (p == 0) return 0;
    if (*(s32 *)(p + 0x7c) != a) return 0;
    return p[0x84];
}

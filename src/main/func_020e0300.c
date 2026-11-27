#include "types.h"

extern u8 *UiWindow_FindActiveSharedMessageWindow(void);

s32 func_020e0300(s32 a)
{
    u8 *p = UiWindow_FindActiveSharedMessageWindow();

    if (p == 0) return 0;
    if (*(s32 *)(p + 0x7c) != a) return 0;
    return *(s32 *)(p + 0x80);
}

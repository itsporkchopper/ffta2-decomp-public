#include "types.h"

extern s32 WMi_CheckStateEx(s32 a, s32 b);
extern void WMi_SetCallbackTable(s32 a, s32 b);
extern s32 WMi_SendCommand(s32 a, s32 b);

s32 WM_EndParent(s32 a)
{
    s32 r;

    r = WMi_CheckStateEx(1, 7);
    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(9, a);
    r = WMi_SendCommand(9, 0);
    if (r == 0) {
        r = 2;
    }
    return r;
}

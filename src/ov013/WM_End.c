#include "types.h"

extern s32 WMi_CheckStateEx(s32 a, s32 b);
extern void WMi_SetCallbackTable(s32 a, s32 b);
extern s32 WMi_SendCommand(s32 a, s32 b);

s32 WM_End(s32 a)
{
    s32 r;

    r = WMi_CheckStateEx(1, 2);
    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(2, a);
    r = WMi_SendCommand(2, 0);
    if (r == 0) {
        r = 2;
    }
    return r;
}

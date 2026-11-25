#include "types.h"

extern s32 WMi_CheckStateEx(s32 a, s32 b);
extern void WMi_SetCallbackTable(s32 a, s32 b);
extern s32 WMi_SendCommand(s32 a, s32 b);

s32 WM_EndScan(s32 a)
{
    s32 r;

    r = WMi_CheckStateEx(1, 5);
    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(0xb, a);
    r = WMi_SendCommand(0xb, 0);
    if (r == 0) {
        r = 2;
    }
    return r;
}

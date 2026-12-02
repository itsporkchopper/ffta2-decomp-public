#include "types.h"

extern s32 WMi_CheckStateEx(s32 a, s32 b);
extern void WMi_SetCallbackTable(s32 a, s32 callbackTable);
extern s32 WMi_SendCommand(s32 a, s32 argumentCount);

s32 WM_EndParent(s32 callbackAddress)
{
    s32 result;

    result = WMi_CheckStateEx(1, 7);
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(9, callbackAddress);
    result = WMi_SendCommand(9, 0);
    if (result == 0) {
        result = 2;
    }
    return result;
}

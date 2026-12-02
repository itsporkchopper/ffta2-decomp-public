#include "types.h"

extern s32 WMi_CheckStateEx(s32 a, s32 b);
extern void WMi_SetCallbackTable(s32 a, s32 callbackTable);
extern s32 WMi_SendCommand(s32 a, s32 argumentCount);

s32 WM_End(s32 callbackAddress)
{
    s32 result;

    result = WMi_CheckStateEx(1, 2);
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(2, callbackAddress);
    result = WMi_SendCommand(2, 0);
    if (result == 0) {
        result = 2;
    }
    return result;
}

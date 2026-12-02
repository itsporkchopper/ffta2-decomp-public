#include "types.h"

extern s32 WMi_CheckIdle(void);
extern void WMi_SetCallbackTable(s32 a, s32 callbackTable);
extern s32 WMi_SendCommand(s32 a, s32 argumentCount);

s32 WM_Reset(s32 callbackAddress)
{
    s32 result;

    result = WMi_CheckIdle();
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(1, callbackAddress);
    result = WMi_SendCommand(1, 0);
    if (result == 0) {
        result = 2;
    }
    return result;
}

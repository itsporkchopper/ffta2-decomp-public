#include "types.h"

extern s32 WMi_CheckStateEx(s32 a, s32 b);
extern u8 *WMi_GetSystemWork(void);
extern void WMi_SetCallbackTable(s32 commandId, s32 callbackTable);
extern s32 WMi_SendCommand(s32 a, s32 b, s32 c);

s32 WMi_StartParentEx(s32 callbackAddress, s32 b)
{
    s32 status;
    u8 *systemWork;

    status = WMi_CheckStateEx(1, 2);
    if (status != 0) {
        return status;
    }
    systemWork = WMi_GetSystemWork();
    *(u16 *)(systemWork + 0x150) = 0;
    *(u32 *)(systemWork + 0x14c) = 0;
    WMi_SetCallbackTable(8, callbackAddress);
    status = WMi_SendCommand(8, 1, b);
    if (status == 0) {
        status = 2;
    }
    return status;
}

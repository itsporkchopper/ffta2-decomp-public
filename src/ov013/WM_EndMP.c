#include "types.h"

typedef struct { u8 p0[4]; u8 *sharedBuffer; } WmSystemWorkView;

extern WmSystemWorkView *WMi_GetSystemWork(void);
extern s32 WMi_CheckStateEx(s32 a, s32 b, s32 c);
extern void DC_InvalidateRange(void *p, u32 n);
extern void WMi_SetCallbackTable(s32 a, s32 callbackTable);
extern s32 WMi_SendCommand(s32 a, s32 argumentCount);

s32 WM_EndMP(s32 callbackAddress)
{
    WmSystemWorkView *systemWork;
    s32 result;

    systemWork = WMi_GetSystemWork();
    result = WMi_CheckStateEx(2, 9, 10);
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(systemWork->sharedBuffer + 0xc, 4);
    if (*(u32 *)(systemWork->sharedBuffer + 0xc) == 0) {
        return 3;
    }
    WMi_SetCallbackTable(0x10, callbackAddress);
    result = WMi_SendCommand(0x10, 0);
    if (result == 0) {
        result = 2;
    }
    return result;
}

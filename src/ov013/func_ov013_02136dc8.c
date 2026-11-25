#include "types.h"

extern s32 WMi_CheckStateEx(s32 a, s32 b);
extern u8 *WMi_GetSystemWork(void);
extern void WMi_SetCallbackTable(s32 a, s32 b);
extern s32 WMi_SendCommand(s32 a, s32 b, s32 c);

s32 func_ov013_02136dc8(s32 a, s32 b)
{
    s32 r;
    u8 *p;

    r = WMi_CheckStateEx(1, 2);
    if (r != 0) {
        return r;
    }
    p = WMi_GetSystemWork();
    *(u16 *)(p + 0x150) = 0;
    *(u32 *)(p + 0x14c) = 0;
    WMi_SetCallbackTable(8, a);
    r = WMi_SendCommand(8, 1, b);
    if (r == 0) {
        r = 2;
    }
    return r;
}

#include "types.h"

extern s32 WirelessDriver_CheckAllowedStates(s32 a, s32 b);
extern u8 *WirelessDriver_GetWork(void);
extern void WirelessDriver_SetCommandCallback(s32 a, s32 b);
extern s32 WirelessDriver_SendCommand(s32 a, s32 b, s32 c);

s32 func_ov013_02136dc8(s32 a, s32 b)
{
    s32 r;
    u8 *p;

    r = WirelessDriver_CheckAllowedStates(1, 2);
    if (r != 0) {
        return r;
    }
    p = WirelessDriver_GetWork();
    *(u16 *)(p + 0x150) = 0;
    *(u32 *)(p + 0x14c) = 0;
    WirelessDriver_SetCommandCallback(8, a);
    r = WirelessDriver_SendCommand(8, 1, b);
    if (r == 0) {
        r = 2;
    }
    return r;
}

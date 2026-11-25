#include "types.h"

extern s32 WirelessDriver_CheckAllowedStates(s32 a, s32 b);
extern void WirelessDriver_SetCommandCallback(s32 a, s32 b);
extern s32 WirelessDriver_SendCommand(s32 a, s32 b);

s32 func_ov013_02136f60(s32 a)
{
    s32 r;

    r = WirelessDriver_CheckAllowedStates(1, 5);
    if (r != 0) {
        return r;
    }
    WirelessDriver_SetCommandCallback(0xb, a);
    r = WirelessDriver_SendCommand(0xb, 0);
    if (r == 0) {
        r = 2;
    }
    return r;
}

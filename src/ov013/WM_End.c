#include "types.h"

extern s32 WirelessDriver_CheckAllowedStates(s32 a, s32 b);
extern void WirelessDriver_SetCommandCallback(s32 a, s32 b);
extern s32 WirelessDriver_SendCommand(s32 a, s32 b);

s32 func_ov013_02136c5c(s32 a)
{
    s32 r;

    r = WirelessDriver_CheckAllowedStates(1, 2);
    if (r != 0) {
        return r;
    }
    WirelessDriver_SetCommandCallback(2, a);
    r = WirelessDriver_SendCommand(2, 0);
    if (r == 0) {
        r = 2;
    }
    return r;
}

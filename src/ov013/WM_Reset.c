#include "types.h"

extern s32 func_ov013_021361e8(void);
extern void WirelessDriver_SetCommandCallback(s32 a, s32 b);
extern s32 WirelessDriver_SendCommand(s32 a, s32 b);

s32 func_ov013_02136c24(s32 a)
{
    s32 r;

    r = func_ov013_021361e8();
    if (r != 0) {
        return r;
    }
    WirelessDriver_SetCommandCallback(1, a);
    r = WirelessDriver_SendCommand(1, 0);
    if (r == 0) {
        r = 2;
    }
    return r;
}

#include "types.h"

typedef struct { u8 p0[4]; u8 *f4; } S;

extern S *WirelessDriver_GetWork(void);
extern s32 WirelessDriver_CheckAllowedStates(s32 a, s32 b, s32 c);
extern void DC_InvalidateRange(void *p, u32 n);
extern void WirelessDriver_SetCommandCallback(s32 a, s32 b);
extern s32 WirelessDriver_SendCommand(s32 a, s32 b);

s32 func_ov013_02137468(s32 a)
{
    S *s;
    s32 r;

    s = WirelessDriver_GetWork();
    r = WirelessDriver_CheckAllowedStates(2, 9, 10);
    if (r != 0) {
        return r;
    }
    DC_InvalidateRange(s->f4 + 0xc, 4);
    if (*(u32 *)(s->f4 + 0xc) == 0) {
        return 3;
    }
    WirelessDriver_SetCommandCallback(0x10, a);
    r = WirelessDriver_SendCommand(0x10, 0);
    if (r == 0) {
        r = 2;
    }
    return r;
}

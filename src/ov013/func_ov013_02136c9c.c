#include "types.h"

typedef struct { void *f0; u16 f4; u8 p6[0xe]; u16 f14; u8 p16[0x1e]; u16 f34; u16 f36; } S;

extern s32 WirelessDriver_CheckAllowedStates(s32 a, s32 b);
extern s32 func_ov013_02136d78(S *s);
extern void WirelessDriver_SetCommandCallback(s32 a, s32 b);
extern void DC_StoreRange(void *p, u32 n);
extern s32 WirelessDriver_SendCommand(s32 a, s32 b, S *c);

s32 func_ov013_02136c9c(s32 a, S *s)
{
    s32 r;

    r = WirelessDriver_CheckAllowedStates(1, 2);
    if (r != 0) {
        return r;
    }
    if (s == 0) {
        return 6;
    }
    if (s->f4 != 0 && s->f0 == 0) {
        return 6;
    }
    if (s->f34 + (s->f14 != 0 ? 0x2a : 0) > 0x200
        || s->f36 + (s->f14 != 0 ? 6 : 0) > 0x200) {
        return 6;
    }
    func_ov013_02136d78(s);
    WirelessDriver_SetCommandCallback(7, a);
    DC_StoreRange(s, 0x40);
    if (s->f4 != 0) {
        DC_StoreRange(s->f0, s->f4);
    }
    r = WirelessDriver_SendCommand(7, 1, s);
    if (r == 0) {
        r = 2;
    }
    return r;
}

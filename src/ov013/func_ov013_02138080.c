#include "types.h"

extern u8 data_ov013_02140060[];

extern s32 WirelessDriver_CheckAllowedStates(s32 a, s32 b, s32 c);
extern void MIi_CpuCopy16(void *src, void *dst, u32 n);
extern void DC_StoreRange(void *p, u32 n);
extern void WirelessDriver_SetCommandCallback(s32 a, s32 b);
extern s32 WirelessDriver_SendCommand(s32 a, s32 b, void *c, u32 d, u32 e, u32 f, u32 g);

s32 func_ov013_02138080(s32 a, void *b, u32 c, u32 d, u16 e, u8 f)
{
    s32 r;

    r = WirelessDriver_CheckAllowedStates(2, 7, 9);
    if (r != 0) {
        return r;
    }
    if (b == 0) {
        return 6;
    }
    if (c > 0x70) {
        return 6;
    }
    MIi_CpuCopy16(b, data_ov013_02140060, c);
    DC_StoreRange(data_ov013_02140060, c);
    WirelessDriver_SetCommandCallback(0x18, a);
    r = WirelessDriver_SendCommand(0x18, 5, data_ov013_02140060, c, d, e, f);
    if (r == 0) {
        r = 2;
    }
    return r;
}

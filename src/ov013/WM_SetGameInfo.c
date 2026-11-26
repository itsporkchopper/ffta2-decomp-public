#include "types.h"

extern u8 gWirelessGameInfoStagingStorage[];

extern s32 WMi_CheckStateEx(s32 a, s32 b, s32 c);
extern void MIi_CpuCopy16(void *src, void *dst, u32 n);
extern void DC_StoreRange(void *p, u32 n);
extern void WMi_SetCallbackTable(s32 a, s32 b);
extern s32 WMi_SendCommand(s32 a, s32 b, void *c, u32 d, u32 e, u32 f, u32 g);

s32 WM_SetGameInfo(s32 a, void *b, u32 c, u32 d, u16 e, u8 f)
{
    s32 r;

    r = WMi_CheckStateEx(2, 7, 9);
    if (r != 0) {
        return r;
    }
    if (b == 0) {
        return 6;
    }
    if (c > 0x70) {
        return 6;
    }
    MIi_CpuCopy16(b, gWirelessGameInfoStagingStorage, c);
    DC_StoreRange(gWirelessGameInfoStagingStorage, c);
    WMi_SetCallbackTable(0x18, a);
    r = WMi_SendCommand(0x18, 5, gWirelessGameInfoStagingStorage, c, d, e, f);
    if (r == 0) {
        r = 2;
    }
    return r;
}

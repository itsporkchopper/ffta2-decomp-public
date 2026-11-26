#include "types.h"

extern u8 gWirelessGameInfoStagingStorage[];

extern s32 WMi_CheckStateEx(s32 a, s32 b, s32 c);
extern void MIi_CpuCopy16(void *src, void *dst, u32 n);
extern void DC_StoreRange(void *p, u32 n);
extern void WMi_SetCallbackTable(s32 a, s32 b);
extern s32 WMi_SendCommand(s32 a, s32 b, void *c, u32 d, u32 e, u32 f, u32 g);

s32 WM_SetGameInfo(s32 callbackAddress, void *gameInfo, u32 gameInfoLength, u32 d, u16 e, u8 f)
{
    s32 result;

    result = WMi_CheckStateEx(2, 7, 9);
    if (result != 0) {
        return result;
    }
    if (gameInfo == 0) {
        return 6;
    }
    if (gameInfoLength > 0x70) {
        return 6;
    }
    MIi_CpuCopy16(gameInfo, gWirelessGameInfoStagingStorage, gameInfoLength);
    DC_StoreRange(gWirelessGameInfoStagingStorage, gameInfoLength);
    WMi_SetCallbackTable(0x18, callbackAddress);
    result = WMi_SendCommand(0x18, 5, gWirelessGameInfoStagingStorage, gameInfoLength, d, e, f);
    if (result == 0) {
        result = 2;
    }
    return result;
}

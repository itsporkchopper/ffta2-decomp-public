#include "types.h"

typedef struct { u8 p0[4]; u8 *sharedBuffer; } SystemWorkSharedBufferView;

extern SystemWorkSharedBufferView *WMi_GetSystemWork(void);
extern s32 WMi_CheckStateEx(s32 a, s32 b, s32 c);
extern void DC_InvalidateRange(void *p, u32 n);
extern void DC_StoreRange(void *p, u32 n);
extern s32 WMi_SendCommand(s32 a, s32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i);

s32 WM_SetMPDataToPortEx(u32 callbackAddress, u32 callbackArgument, u32 sendData, u32 sendDataSize, u16 e, u16 port, u16 g)
{
    s32 ok;
    s32 result;
    u8 *sharedBuffer;

    ok = 1;
    sharedBuffer = WMi_GetSystemWork()->sharedBuffer;
    result = WMi_CheckStateEx(2, 9, 10);
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(sharedBuffer + 0x3c, 2);
    DC_InvalidateRange(sharedBuffer + 0x188, 2);
    if (*(u16 *)(sharedBuffer + 0x188) == 0) {
        DC_InvalidateRange(sharedBuffer + 0x182, 2);
        ok = *(u16 *)(sharedBuffer + 0x182);
        DC_InvalidateRange(sharedBuffer + 0x86, 2);
    }
    if (sendData == 0) {
        return 6;
    }
    if (ok == 0) {
        return 7;
    }
    DC_InvalidateRange(sharedBuffer + 0x7c, 2);
    if (sendData == *(u32 *)(sharedBuffer + 0x7c)) {
        return 6;
    }
    if (sendDataSize > 0x200) {
        return 6;
    }
    if (sendDataSize == 0) {
        return 6;
    }
    DC_StoreRange((void *)sendData, sendDataSize);
    result = WMi_SendCommand(0xf, 7, sendData, sendDataSize, e, port, g, callbackAddress, callbackArgument);
    if (result == 0) {
        result = 2;
    }
    return result;
}

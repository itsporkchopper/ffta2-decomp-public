#include "types.h"

typedef struct { u8 p0[0x4]; u8 *sharedBuffer; } SystemWorkSharedBufferView;

extern SystemWorkSharedBufferView *WMi_GetSystemWork(void);
extern s32 WMi_CheckStateEx(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void DC_InvalidateRange(void *p, u32 n);
extern void WMi_SetCallbackTable(s32 commandId, s32 callbackTable);
extern s32 WMi_SendCommand(s32 a, s32 b, s32 c);

s32 WM_Disconnect(s32 callbackAddress, u32 aid)
{
    SystemWorkSharedBufferView *systemWork;
    s32 result;
    u16 state;

    systemWork = WMi_GetSystemWork();
    result = WMi_CheckStateEx(5, 7, 9, 8, 10, 11);
    if (result != 0) {
        return result;
    }
    state = *(u16 *)systemWork->sharedBuffer;
    if (state == 7 || state == 9) {
        if (aid < 1 || aid > 15) {
            return 6;
        }
        DC_InvalidateRange(systemWork->sharedBuffer + 0x182, 2);
        if (!(*(u16 *)(systemWork->sharedBuffer + 0x182) & (1 << aid))) {
            return 7;
        }
    } else if (aid != 0) {
        return 6;
    }
    WMi_SetCallbackTable(0xd, callbackAddress);
    result = WMi_SendCommand(0xd, 1, 1 << aid);
    if (result == 0) {
        result = 2;
    }
    return result;
}

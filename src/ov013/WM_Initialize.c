#include "types.h"

typedef struct { u32 arm7Buffer; u32 sharedBuffer; u32 f8; u32 fc; u32 fifoReceiveBuffer; } SystemWorkBufferView;

extern s32 WM_Init(s32 workBuffer, s32 dmaChannel);
extern void WMi_SetCallbackTable(s32 commandId, s32 callbackTable);
extern SystemWorkBufferView *WMi_GetSystemWork(void);
extern s32 WMi_SendCommand(s32 a, s32 b, u32 c, u32 d, u32 e);

s32 WM_Initialize(s32 workBuffer, s32 callbackAddress, s32 dmaChannel)
{
    SystemWorkBufferView *systemWork;
    s32 result;

    result = WM_Init(workBuffer, dmaChannel);
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(0, callbackAddress);
    systemWork = WMi_GetSystemWork();
    result = WMi_SendCommand(0, 3, systemWork->arm7Buffer, systemWork->sharedBuffer, systemWork->fifoReceiveBuffer);
    if (result == 0) {
        result = 2;
    }
    return result;
}

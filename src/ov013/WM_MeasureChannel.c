#include "types.h"

typedef struct { u16 commandId; u16 f2; u16 f4; u16 f6; u16 f8; } MeasureChannelCommand;

extern u8 *WMi_GetSystemWork(void);
extern s32 WMi_CheckStateEx(s32 a, s32 b);
extern void WMi_SetCallbackTable(s32 commandId, s32 callbackTable);
extern s32 WMi_SendCommandDirect(MeasureChannelCommand *commandData, s32 n);

s32 WM_MeasureChannel(s32 callbackAddress, u16 b, u16 c, u16 d, u16 e)
{
    MeasureChannelCommand command;
    s32 result;

    WMi_GetSystemWork();
    result = WMi_CheckStateEx(1, 2);
    if (result != 0) {
        return result;
    }
    WMi_SetCallbackTable(0x1e, callbackAddress);
    command.commandId = 0x1e;
    command.f2 = b;
    command.f4 = c;
    command.f6 = d;
    command.f8 = e;
    result = WMi_SendCommandDirect(&command, 10);
    if (result == 0) {
        result = 2;
    }
    return result;
}

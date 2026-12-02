#include "types.h"

typedef struct { u16 commandId; u16 f2; void *f4; u8 f8[0x18]; u32 f20; u16 f24; u16 f26; } ConnectCommand;

extern s32 WMi_CheckStateEx(s32 a, s32 b);
extern void DC_StoreRange(void *p, u32 n);
extern u8 *WMi_GetSystemWork(void);
extern void WMi_SetCallbackTable(s32 commandId, s32 callbackTable);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void MI_CpuFill8(void *dst, s32 v, u32 n);
extern s32 WMi_SendCommandDirect(ConnectCommand *commandData, s32 n);

s32 WM_StartConnectEx(s32 callbackAddress, u16 *p, void *src, u32 d, u16 e)
{
    ConnectCommand command;
    s32 result;
    u8 *systemWork;

    result = WMi_CheckStateEx(1, 2);
    if (result != 0) {
        return result;
    }
    if (p == 0) {
        return 6;
    }
    DC_StoreRange(p, *p * 2);
    systemWork = WMi_GetSystemWork();
    *(u16 *)(systemWork + 0x150) = 0;
    *(u32 *)(systemWork + 0x14c) = 0;
    WMi_SetCallbackTable(0xc, callbackAddress);
    command.commandId = 0xc;
    command.f4 = p;
    if (src != 0) {
        MI_CpuCopy8(src, command.f8, 0x18);
    } else {
        MI_CpuFill8(command.f8, 0, 0x18);
    }
    command.f20 = d;
    command.f26 = e;
    result = WMi_SendCommandDirect(&command, 0x28);
    if (result == 0) {
        result = 2;
    }
    return result;
}

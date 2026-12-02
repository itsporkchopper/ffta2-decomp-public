#include "types.h"

typedef struct { u16 commandId; u16 f2; u32 receiveBuffer; u32 f8; u32 sendBuffer; u32 sendBufferSize; u8 f14[0x1c]; u8 mpParameters[0x10]; } WmStartMpCommand;
typedef struct { u8 p0[4]; u8 *f4; } WmSystemWorkView;

extern WmSystemWorkView *WMi_GetSystemWork(void);
extern s32 WMi_CheckStateEx(s32 a, s32 b, s32 c);
extern void DC_InvalidateRange(void *p, u32 n);
extern s32 WM_GetMPReceiveBufferSize(void);
extern s32 WM_GetMPSendBufferSize(void);
extern void WMi_SetCallbackTable(s32 commandId, s32 callbackTable);
extern void MIi_CpuClear32(s32 v, void *dst, u32 n);
extern void MIi_CpuCopy32(void *src, void *dst, u32 n);
extern s32 WMi_SendCommandDirect(WmStartMpCommand *commandData, s32 n);

s32 WMi_StartMP(s32 callbackAddress, u32 receiveBuffer, s32 receiveBufferSize, u32 sendBuffer, u16 sendBufferSize, void *mpParameters)
{
    WmStartMpCommand command;
    u8 *systemWorkBuffer;
    s32 status;

    systemWorkBuffer = WMi_GetSystemWork()->f4;
    status = WMi_CheckStateEx(2, 7, 8);
    if (status != 0) {
        return status;
    }
    DC_InvalidateRange(systemWorkBuffer + 0x188, 2);
    DC_InvalidateRange(systemWorkBuffer + 0xc6, 2);
    if (*(u16 *)(systemWorkBuffer + 0x188) != 0 && *(u16 *)(systemWorkBuffer + 0xc6) != 1) {
        return 3;
    }
    DC_InvalidateRange(systemWorkBuffer + 0xc, 4);
    if (*(u32 *)(systemWorkBuffer + 0xc) == 1) {
        return 3;
    }
    if (receiveBufferSize & 0x3f) {
        return 6;
    }
    if (sendBufferSize & 0x1f) {
        return 6;
    }
    DC_InvalidateRange(systemWorkBuffer + 0x9c, 2);
    if (*(u16 *)(systemWorkBuffer + 0x9c) == 0) {
        if (receiveBufferSize < WM_GetMPReceiveBufferSize()) {
            return 6;
        }
        if (sendBufferSize < WM_GetMPSendBufferSize()) {
            return 6;
        }
    }
    WMi_SetCallbackTable(0xe, callbackAddress);
    MIi_CpuClear32(0, &command, 0x40);
    command.commandId = 0xe;
    command.receiveBuffer = receiveBuffer;
    command.f8 = (u32)receiveBufferSize >> 1;
    command.sendBuffer = sendBuffer;
    command.sendBufferSize = sendBufferSize;
    MIi_CpuClear32(0, command.f14, 0x1c);
    MIi_CpuCopy32(mpParameters, command.mpParameters, 0x10);
    status = WMi_SendCommandDirect(&command, 0x40);
    if (status == 0) {
        status = 2;
    }
    return status;
}

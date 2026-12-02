#include "types.h"

typedef struct { u32 scanBuffer; u16 channel; u16 maxChannelTime; u8 f8; u8 f9; u8 fa; u8 fb; u8 fc; u8 fd; } WhScanParam;
typedef struct { u16 commandId; u16 channel; u32 scanBuffer; u16 maxChannelTime; u8 fa; u8 fb; u8 fc; u8 fd; u8 fe; u8 ff; } ScanCommand;

extern s32 WMi_CheckStateEx(s32 a, s32 b, s32 c, s32 d);
extern void WMi_SetCallbackTable(s32 commandId, s32 callbackTable);
extern s32 WMi_SendCommandDirect(ScanCommand *commandData, s32 n);

s32 WM_StartScan(s32 callbackAddress, WhScanParam *scanParameters)
{
    ScanCommand command;
    s32 result;

    result = WMi_CheckStateEx(3, 2, 3, 5);
    if (result != 0) {
        return result;
    }
    if (scanParameters == 0) {
        return 6;
    }
    if (scanParameters->scanBuffer == 0) {
        return 6;
    }
    if (scanParameters->channel < 1 || scanParameters->channel > 14) {
        return 6;
    }
    WMi_SetCallbackTable(0xa, callbackAddress);
    command.commandId = 0xa;
    command.channel = scanParameters->channel;
    command.scanBuffer = scanParameters->scanBuffer;
    command.maxChannelTime = scanParameters->maxChannelTime;
    command.fa = scanParameters->f8;
    command.fb = scanParameters->f9;
    command.fc = scanParameters->fa;
    command.fd = scanParameters->fb;
    command.fe = scanParameters->fc;
    command.ff = scanParameters->fd;
    result = WMi_SendCommandDirect(&command, 0x10);
    if (result == 0) {
        result = 2;
    }
    return result;
}

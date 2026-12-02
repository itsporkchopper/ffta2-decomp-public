#include "types.h"

typedef struct {
    u8 p0[0x80e];
    u16 aidBitmap;
    u8 p810[6];
    u16 port;
    u8 p18[4];
    u16 state;
} DataSharingInfo;

extern void WM_SetPortCallback(u32 port, s32 callback, s32 callbackArgument);

s32 WM_EndDataSharing(DataSharingInfo *dataSharingInfo)
{
    if (dataSharingInfo == 0) {
        return 6;
    }
    if (dataSharingInfo->aidBitmap == 0) {
        return 3;
    }
    WM_SetPortCallback(dataSharingInfo->port, 0, 0);
    dataSharingInfo->aidBitmap = 0;
    dataSharingInfo->state = 0;
    return 0;
}

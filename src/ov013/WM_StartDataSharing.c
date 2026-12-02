#include "types.h"

typedef struct {
    u16 f0;
    u8 p2[0x806];
    u16 writeIndex;
    u16 sendIndex;
    u16 readIndex;
    u16 aidBitmap;
    u16 dataLength;
    u16 stationCount;
    u16 dataSetLength;
    u16 port;
    u16 doubleMode;
    u16 currentSequence;
    u16 state;
} DataSharingInfo;

extern s32 WMi_CheckStateEx(s32 a, s32 b, s32 c);
extern s32 WM_GetAID(void);
extern u16 WMi_GetMPReadyAIDs(void);
extern void MIi_CpuClearFast(s32 v, void *dst, u32 n);
extern u32 MATH_CountPopulation(u16 x);
extern void WM_SetPortCallback(u32 port, void *callback, void *callbackArgument);
extern s32 WM_SetMPDataToPortEx(void *callbackAddress, void *callbackArgument, void *sendData, u32 sendDataSize, u32 e, u32 port, u32 g);
extern void WmDataSharingSetDataCallback(void);
extern void WmDataSharingReceiveCallback_Parent(void);
extern void WmDataSharingReceiveCallback_Child(void);

#pragma opt_strength_reduction off
s32 WM_StartDataSharing(DataSharingInfo *dataSharingInfo, u32 port, u32 aidBitmap, u32 dataLength, s32 doubleMode)
{
    s32 result;
    s32 slot;
    u32 stationCount;
    s32 i;
    DataSharingInfo *s;
    u8 *sendSet;
    s32 readyAids;

    readyAids = 1;
    result = WMi_CheckStateEx(2, 9, 10);
    if (result != 0) {
        return result;
    }
    if (dataSharingInfo == 0) {
        return 6;
    }
    if (port >= 0x10) {
        return 6;
    }
    if (aidBitmap == 0) {
        return 6;
    }
    slot = WM_GetAID();
    if (slot == 0) {
        readyAids = WMi_GetMPReadyAIDs();
    }
    MIi_CpuClearFast(0, dataSharingInfo, 0x820);
    dataSharingInfo->writeIndex = 0;
    dataSharingInfo->sendIndex = 0;
    dataSharingInfo->readIndex = 0;
    dataSharingInfo->dataLength = dataLength;
    dataSharingInfo->port = port;
    dataSharingInfo->aidBitmap = 0;
    dataSharingInfo->doubleMode = doubleMode != 0;
    dataSharingInfo->aidBitmap = aidBitmap | (1 << slot);
    stationCount = MATH_CountPopulation(aidBitmap | (1 << slot));
    dataSharingInfo->stationCount = stationCount;
    dataSharingInfo->dataSetLength = dataLength * stationCount;
    if (dataSharingInfo->dataSetLength > 0x1fc) {
        dataSharingInfo->aidBitmap = 0;
        return 6;
    }
    dataSharingInfo->dataSetLength = dataSharingInfo->dataSetLength + 4;
    dataSharingInfo->state = 1;
    if (slot == 0) {
        slot = readyAids | 1;
        for (i = 0; i < 4; i++) {
            *(u16 *)((u8 *)dataSharingInfo + i * 0x200) = dataSharingInfo->aidBitmap & slot;
        }
        WM_SetPortCallback(port, WmDataSharingReceiveCallback_Parent, dataSharingInfo);
        sendSet = (u8 *)dataSharingInfo;
        s = dataSharingInfo;
        for (i = 0; i < (s->doubleMode == 1 ? 2 : 1); i++) {
            s->writeIndex = (s->writeIndex + 1) & 3;
            result = WM_SetMPDataToPortEx(WmDataSharingSetDataCallback, dataSharingInfo, sendSet, s->dataSetLength, (u16)(s->aidBitmap & readyAids), s->port, 1);
            if (result == 7) {
                *(u16 *)((u8 *)dataSharingInfo + i * 2 + 0x800) = 0xffff;
                s->sendIndex = (s->sendIndex + 1) & 3;
            } else if (result != 0 && result != 2) {
                s->state = 5;
                return 1;
            }
            sendSet += 0x200;
        }
    } else {
        dataSharingInfo->sendIndex = 3;
        WM_SetPortCallback(port, WmDataSharingReceiveCallback_Child, dataSharingInfo);
    }
    return 0;
}
#pragma opt_strength_reduction reset

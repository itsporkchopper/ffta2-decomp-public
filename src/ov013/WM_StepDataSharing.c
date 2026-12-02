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
extern s32 WM_SetMPDataToPortEx(void *callbackAddress, void *callbackArgument, void *sendData, u32 sendDataSize, u32 e, u32 port, u32 g);
extern void MIi_CpuCopy16(void *src, void *dst, u32 n);
extern void WmDataSharingSendDataSet(DataSharingInfo *p, s32 v);
extern void WmDataSharingReceiveData(DataSharingInfo *p, s32 v, void *q);
extern void WmDataSharingSetDataCallback(void);

#pragma opt_lifetimes off
s32 WM_StepDataSharing(DataSharingInfo *dataSharingInfo, void *sendData, void *dataSet)
{
    u32 readyAids;
    s32 state;
    s32 r;
    s32 suppressParentBit;
    s32 slot;
    s32 idx;
    s32 sendRequested;
    u8 *sendSet;
    s32 stepResult;

    r = WMi_CheckStateEx(2, 9, 10);
    if (r != 0) {
        return r;
    }
    if (dataSharingInfo == 0) {
        return 6;
    }
    if (sendData == 0) {
        return 6;
    }
    if (dataSet == 0) {
        return 6;
    }
    slot = WM_GetAID();
    if (slot == 0) {
        readyAids = WMi_GetMPReadyAIDs();
    }
    state = dataSharingInfo->state;
    if (state == 5) {
        return 1;
    }
    if (state != 1 && state != 4) {
        return 3;
    }
    stepResult = 5;
    if (slot == 0) {
        suppressParentBit = slot = 0;
        if (state == 4) {
            dataSharingInfo->state = 1;
            idx = (dataSharingInfo->writeIndex + 3) & 3;
            r = WM_SetMPDataToPortEx(WmDataSharingSetDataCallback, dataSharingInfo, (u8 *)dataSharingInfo + (idx << 9), dataSharingInfo->dataSetLength, (u16)(dataSharingInfo->aidBitmap & readyAids), dataSharingInfo->port, 1);
            if (r == 7) {
                *(u16 *)((u8 *)dataSharingInfo + idx * 2 + 0x800) = 0xffff;
                dataSharingInfo->sendIndex = (dataSharingInfo->sendIndex + 1) & 3;
            } else if (r != 0 && r != 2) {
                dataSharingInfo->state = 5;
                return 1;
            }
        }
        if (dataSharingInfo->readIndex != dataSharingInfo->sendIndex) {
            idx = dataSharingInfo->readIndex << 9;
            *(u16 *)((u8 *)dataSharingInfo + idx) |= 1;
            MIi_CpuCopy16((u8 *)dataSharingInfo + (dataSharingInfo->readIndex << 9), dataSet, 0x200);
            slot = 1;
            stepResult = 0;
            dataSharingInfo->currentSequence = *(u16 *)((u8 *)dataSharingInfo + dataSharingInfo->readIndex * 2 + 0x800);
            dataSharingInfo->readIndex = (dataSharingInfo->readIndex + 1) & 3;
            if (dataSharingInfo->doubleMode == 0 && readyAids != 0 && *(u16 *)((u8 *)dataSharingInfo + (dataSharingInfo->writeIndex << 9)) == 1) {
                suppressParentBit = slot;
            } else {
                suppressParentBit = 0;
            }
        }
        WmDataSharingSendDataSet(dataSharingInfo, 0);
        if (slot != 0) {
            WmDataSharingReceiveData(dataSharingInfo, 0, sendData);
            if (dataSharingInfo->doubleMode == 0) {
                WmDataSharingSendDataSet(dataSharingInfo, suppressParentBit);
            }
        }
    } else {
        sendRequested = 0;
        if (state == 4) {
            sendRequested = 1;
            dataSharingInfo->state = 1;
        } else if (dataSharingInfo->readIndex != dataSharingInfo->writeIndex) {
            idx = dataSharingInfo->readIndex << 9;
            r = *(u16 *)((u8 *)dataSharingInfo + idx);
            if (!(r & 1)) {
                *(u16 *)((u8 *)dataSharingInfo + idx) = r | 1;
            } else {
                MIi_CpuCopy16((u8 *)dataSharingInfo + idx, dataSet, 0x200);
                sendRequested = 1;
                stepResult = 0;
                dataSharingInfo->currentSequence = *(u16 *)((u8 *)dataSharingInfo + dataSharingInfo->readIndex * 2 + 0x800);
                dataSharingInfo->readIndex = (dataSharingInfo->readIndex + 1) & 3;
            }
        }
        if (sendRequested != 0) {
            sendSet = (u8 *)dataSharingInfo + (dataSharingInfo->sendIndex << 9);
            MIi_CpuCopy16(sendData, sendSet + 0x20, dataSharingInfo->dataLength);
            r = WM_SetMPDataToPortEx(WmDataSharingSetDataCallback, dataSharingInfo, sendSet + 0x20, dataSharingInfo->dataLength, dataSharingInfo->aidBitmap, dataSharingInfo->port, 1);
            dataSharingInfo->sendIndex = (dataSharingInfo->sendIndex + 1) & 3;
            if (r != 2 && r != 0) {
                dataSharingInfo->state = 5;
                stepResult = 1;
            }
        }
    }
    return stepResult;
}
#pragma opt_lifetimes reset

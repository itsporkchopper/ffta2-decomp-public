#include "types.h"

typedef struct {
    u8 p0[0x808];
    u16 writeIndex;
    u8 pa[0xa];
    u16 dataSetLength;
    u8 p16[6];
    u16 state;
} DataSharingInfo;

typedef struct {
    u16 f0;
    u16 errorCode;
    u16 eventCode;
    u8 p6[6];
    u16 *receivedData;
    u16 receivedLength;
    u8 p12[8];
    u16 f1a;
    DataSharingInfo *dataSharingInfo;
} WmPortCallbackMessage;

extern s32 WM_GetAID(void);
extern void MIi_CpuCopy16(void *src, void *dst, u32 n);

void WmDataSharingReceiveCallback_Child(WmPortCallbackMessage *message)
{
    DataSharingInfo *dataSharingInfo;
    u32 receivedLength;
    u32 receivedAidBitmap;
    u16 *receivedData;
    s32 ownAid;

    dataSharingInfo = message->dataSharingInfo;
    if (dataSharingInfo == 0) {
        return;
    }
    if (message->errorCode == 0) {
        switch (message->eventCode) {
        case 0x15:
            receivedData = message->receivedData;
            receivedLength = message->receivedLength;
            receivedAidBitmap = *receivedData;
            ownAid = WM_GetAID();
            if (receivedLength != dataSharingInfo->dataSetLength) {
                if (receivedLength > 0x200) {
                    receivedLength = 0x200;
                }
            }
            if (receivedLength < 4) {
                return;
            }
            if (!(receivedAidBitmap & (1 << ownAid))) {
                return;
            }
            MIi_CpuCopy16(receivedData, (u8 *)dataSharingInfo + (dataSharingInfo->writeIndex << 9), receivedLength);
            *(u16 *)((u8 *)dataSharingInfo + dataSharingInfo->writeIndex * 2 + 0x800) = message->f1a >> 1;
            dataSharingInfo->writeIndex = (dataSharingInfo->writeIndex + 1) & 3;
            break;
        case 7:
        case 9:
        case 0x19:
        case 0x1a:
            break;
        }
    } else {
        dataSharingInfo->state = 5;
    }
}

#include "types.h"

typedef struct {
    u8 p0[0x808];
    u16 writeIndex;
    u8 pa[0xe];
    u16 doubleMode;
    u8 p1a[2];
    u16 state;
} DataSharingInfo;

typedef struct {
    u16 f0;
    u16 errorCode;
    u16 eventCode;
    u8 p6[6];
    u32 receivedData;
    u8 p10[2];
    u16 aid;
    u8 p14[8];
    DataSharingInfo *dataSharingInfo;
} WmPortCallbackMessage;

extern void WmDataSharingReceiveData(DataSharingInfo *b, u32 v, u32 q);
extern void WmDataSharingSendDataSet(DataSharingInfo *b, s32 v);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 v);

#pragma opt_propagation off
void WmDataSharingReceiveCallback_Parent(WmPortCallbackMessage *message)
{
    DataSharingInfo *dataSharingInfo;
    u32 aid;
    u32 one;
    u32 savedInterrupts;
    s32 aidClearMask;
    s32 setIndex;
    u16 nextSetIndex;

    dataSharingInfo = message->dataSharingInfo;
    if (dataSharingInfo == 0) {
        return;
    }
    if (message->errorCode == 0) {
    switch (message->eventCode) {
    case 0x15:
        WmDataSharingReceiveData(dataSharingInfo, message->aid, message->receivedData);
        WmDataSharingSendDataSet(dataSharingInfo, 0);
        return;
    case 7:
        WmDataSharingSendDataSet(dataSharingInfo, 0);
        return;
    case 9:
    case 0x1a:
        aid = message->aid;
        one = 1;
        savedInterrupts = OS_DisableInterrupts();
        setIndex = dataSharingInfo->writeIndex;
        aidClearMask = ~(one << aid);
        *(u16 *)((u8 *)dataSharingInfo + (setIndex << 9)) &= aidClearMask;
        if (dataSharingInfo->doubleMode == 1) {
            nextSetIndex = (setIndex + 1) & 3;
            *(u16 *)((u8 *)dataSharingInfo + (nextSetIndex << 9)) &= aidClearMask;
        }
        OS_RestoreInterrupts(savedInterrupts);
        WmDataSharingSendDataSet(dataSharingInfo, 0);
        if (dataSharingInfo->doubleMode == 1) {
            WmDataSharingSendDataSet(dataSharingInfo, 0);
        }
        return;
    case 0x19:
        break;
    }
    } else {
        dataSharingInfo->state = 5;
    }
}
#pragma opt_propagation reset

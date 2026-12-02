#include "types.h"

typedef struct {
    u16 f0;
    u8 p2[0x806];
    u16 writeIndex;
    u16 sendIndex;
    u16 fc;
    u16 aidBitmap;
    u16 f10;
    u16 f12;
    u16 dataSetLength;
    u16 port;
    u16 doubleMode;
    u16 f1a;
    u16 state;
} DataSharingInfo;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 v);
extern u16 WMi_GetMPReadyAIDs(void);
extern void MIi_CpuClear16(s32 v, void *dst, u32 n);
extern s32 WM_SetMPDataToPortEx(void *cb, void *p, void *q, u32 d, u32 e, u32 f, u32 g);
extern void WmDataSharingSetDataCallback(void);

#pragma opt_common_subs off
void WmDataSharingSendDataSet(DataSharingInfo *dataSharingInfo, s32 suppressParentBit)
{
    u32 irq;
    s32 nextWriteIndex;
    s32 currentWriteIndex;
    s32 readyAids;
    s32 preparedSetIndex;
    s32 result;

    irq = OS_DisableInterrupts();
    if (*(u16 *)((u8 *)dataSharingInfo + (dataSharingInfo->writeIndex << 9)) == 0) {
        readyAids = WMi_GetMPReadyAIDs();
        currentWriteIndex = dataSharingInfo->writeIndex;
        nextWriteIndex = (currentWriteIndex + 1) & 3;
        if (dataSharingInfo->doubleMode == 1) {
            preparedSetIndex = (nextWriteIndex + 1) & 3;
        } else {
            preparedSetIndex = nextWriteIndex;
        }
        MIi_CpuClear16(0, (u8 *)dataSharingInfo + (preparedSetIndex << 9), 0x200);
        *(u16 *)((u8 *)dataSharingInfo + (preparedSetIndex << 9)) = dataSharingInfo->aidBitmap & (readyAids | 1);
        dataSharingInfo->writeIndex = nextWriteIndex;
        *(u16 *)((u8 *)dataSharingInfo + (currentWriteIndex << 9)) = dataSharingInfo->aidBitmap;
        if (suppressParentBit == 1) {
            *(u16 *)((u8 *)dataSharingInfo + (currentWriteIndex << 9)) &= ~1;
        }
        OS_RestoreInterrupts(irq);
        result = WM_SetMPDataToPortEx(WmDataSharingSetDataCallback, dataSharingInfo, (u8 *)dataSharingInfo + (currentWriteIndex << 9), dataSharingInfo->dataSetLength, (u16)(dataSharingInfo->aidBitmap & readyAids), dataSharingInfo->port, 1);
        if (result == 7) {
            *(u16 *)((u8 *)dataSharingInfo + currentWriteIndex * 2 + 0x800) = 0xffff;
            dataSharingInfo->sendIndex = (dataSharingInfo->sendIndex + 1) & 3;
        } else if (result != 0 && result != 2) {
            dataSharingInfo->state = 5;
        }
    } else {
        OS_RestoreInterrupts(irq);
    }
}
#pragma opt_common_subs reset

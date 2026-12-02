#include "types.h"

typedef struct {
    u8 p0[0x808];
    u16 writeIndex;
    u8 pa[4];
    u16 aidBitmap;
    u16 dataLength;
    u8 p12[6];
    u16 doubleMode;
} DataSharingInfo;

extern u32 WmGetSharedDataAddress(DataSharingInfo *b, u32 v, u32 base, u32 n);
extern void MIi_CpuCopy16(void *src, void *dst, u32 n);
extern void MIi_CpuClear16(s32 v, void *dst, u32 n);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 v);

#pragma opt_common_subs off
void WmDataSharingReceiveData(DataSharingInfo *dataSharingInfo, u32 aid, void *stationData)
{
    u16 aidBit;
    u32 aidBitmap;
    s32 setIndex;
    void *destination;
    u32 irq;

    aidBit = 1 << aid;
    aidBitmap = dataSharingInfo->aidBitmap;
    if (!(aidBitmap & aidBit)) {
        return;
    }
    setIndex = dataSharingInfo->writeIndex;
    if (!(*(u16 *)((u8 *)dataSharingInfo + (setIndex << 9)) & aidBit)) {
        if (dataSharingInfo->doubleMode != 1) {
            return;
        }
        setIndex = (setIndex + 1) & 3;
        if (!(*(u16 *)((u8 *)dataSharingInfo + (setIndex << 9)) & aidBit)) {
            return;
        }
    }
    destination = (void *)WmGetSharedDataAddress(dataSharingInfo, aidBitmap, (u32)dataSharingInfo + (setIndex << 9) + 4, aid);
    if (stationData != 0) {
        MIi_CpuCopy16(stationData, destination, dataSharingInfo->dataLength);
    } else {
        MIi_CpuClear16(0, destination, dataSharingInfo->dataLength);
    }
    irq = OS_DisableInterrupts();
    *(u16 *)((u8 *)dataSharingInfo + (setIndex << 9)) &= ~aidBit;
    *(u16 *)((u8 *)dataSharingInfo + 2 + (setIndex << 9)) |= aidBit;
    OS_RestoreInterrupts(irq);
}
#pragma opt_common_subs reset

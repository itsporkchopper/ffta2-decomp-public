#include "types.h"

typedef struct {
    u8 p0[0x80a];
    u16 sendIndex;
    u8 pc[0xe];
    u16 f1a;
    u16 state;
} DataSharingInfo;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u8 p6[4];
    u16 port;
    u8 pc[0xe];
    u16 f1a;
    u8 p1c[4];
    DataSharingInfo *callbackArgument;
} M;

extern u8 *WMi_GetSystemWork(void);
extern s32 WM_GetAID(void);
extern void WmDataSharingReceiveCallback_Parent(void);
extern void WmDataSharingReceiveCallback_Child(void);

void WmDataSharingSetDataCallback(M *m)
{
    u8 *systemWork;
    u32 registeredCallback;
    DataSharingInfo *dataSharingInfo;
    s32 slot;

    systemWork = WMi_GetSystemWork();
    registeredCallback = *(u32 *)(systemWork + m->port * 4 + 0xcc);
    dataSharingInfo = *(DataSharingInfo **)(systemWork + m->port * 4 + 0x10c);
    if (registeredCallback != (u32)WmDataSharingReceiveCallback_Parent && registeredCallback != (u32)WmDataSharingReceiveCallback_Child) {
        return;
    }
    if (dataSharingInfo == 0) {
        return;
    }
    if (dataSharingInfo != m->callbackArgument) {
        return;
    }
    slot = WM_GetAID();
    if (m->f2 == 0) {
        if (slot != 0) {
            return;
        }
        *(u16 *)((u8 *)dataSharingInfo + dataSharingInfo->sendIndex * 2 + 0x800) = m->f1a >> 1;
        dataSharingInfo->sendIndex = (dataSharingInfo->sendIndex + 1) & 3;
    } else if (m->f2 == 10) {
        if (slot != 0) {
            dataSharingInfo->sendIndex = (dataSharingInfo->sendIndex + 3) & 3;
        }
        dataSharingInfo->state = 4;
    } else {
        dataSharingInfo->state = 5;
    }
}

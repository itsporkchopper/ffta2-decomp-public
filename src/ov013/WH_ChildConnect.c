#include "wireless_found_parents.h"

extern void WH_ChangeSysState(s32 a);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void DC_FlushRange(void *a, u32 b);
extern void DC_WaitWriteBufferEmpty(void);
extern s32 WH_StateInStartChild(void);
extern u32 gWhRecvBufferSize;
extern u32 gWhSendBufferSize;
extern u32 gWirelessConnectMode;
extern WirelessFoundParentRecord gWhBssDesc[1];

s32 WH_ChildConnect(u32 mode, void *source)
{
    gWhRecvBufferSize = 0xc0;
    gWhSendBufferSize = 0x20;
    gWirelessConnectMode = mode;
    WH_ChangeSysState(3);
    switch (mode) {
    case 1:
    case 3:
    case 5:
        MI_CpuCopy8(source, gWhBssDesc, 0xc0);
        DC_FlushRange(gWhBssDesc, 0xc0);
        DC_WaitWriteBufferEmpty();
        return WH_StateInStartChild();
    }
    return 0;
}

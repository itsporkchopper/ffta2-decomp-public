#include "types.h"

extern void WH_ChangeSysState(s32 a);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void DC_FlushRange(void *a, u32 b);
extern void DC_WaitWriteBufferEmpty(void);
extern s32 WH_StateInStartChild(void);
extern u32 gWhRecvBufferSize;
extern u32 gWhSendBufferSize;
extern u32 gWirelessConnectMode;
extern u8 gWhBssDesc[];

s32 WH_ChildConnect(u32 a, void *b)
{
    gWhRecvBufferSize = 0xc0;
    gWhSendBufferSize = 0x20;
    gWirelessConnectMode = a;
    WH_ChangeSysState(3);
    switch (a) {
    case 1:
    case 3:
    case 5:
        MI_CpuCopy8(b, gWhBssDesc, 0xc0);
        DC_FlushRange(gWhBssDesc, 0xc0);
        DC_WaitWriteBufferEmpty();
        return WH_StateInStartChild();
    }
    return 0;
}

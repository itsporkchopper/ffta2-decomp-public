#include "types.h"

typedef struct {
    u32 f0;
    u16 f4;
    u8 pad6[6];
    u16 fc, fe, f10, f12, f14, f16, f18;
    u8 pad1a[0x18];
    u16 f32, f34, f36;
} S;

extern void WH_ChangeSysState(s32 a);
extern s32 WH_StateInSetParentParam(void);
extern u16 WM_GetDispersionBeaconPeriod(void);
extern u32 gWhRecvBufferSize;
extern u32 gWhSendBufferSize;
extern u32 gWirelessConnectMode;
extern S gWhParentParam;

s32 WH_ParentConnect(u32 a, u16 b, u16 c)
{
    gWhRecvBufferSize = 0x80;
    gWhSendBufferSize = 0x20;
    gWirelessConnectMode = a;
    WH_ChangeSysState(3);
    gWhParentParam.fc = b;
    gWhParentParam.f32 = c;
    gWhParentParam.f18 = WM_GetDispersionBeaconPeriod();
    gWhParentParam.f34 = 0x1c;
    gWhParentParam.f36 = 0xc;
    gWhParentParam.f10 = 1;
    gWhParentParam.f16 = 0;
    gWhParentParam.f12 = 0;
    gWhParentParam.fe = 1;
    gWhParentParam.f14 = (a == 2) ? 1 : 0;
    switch (a) {
    case 0:
    case 2:
    case 4:
        return WH_StateInSetParentParam();
    }
    return 0;
}

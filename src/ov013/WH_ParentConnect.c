#include "wireless_wh_parent_param.h"

__declspec(align(32)) WhParentParam gWhParentParam;

extern void WH_ChangeSysState(s32 a);
extern s32 WH_StateInSetParentParam(void);
extern u16 WM_GetDispersionBeaconPeriod(void);
extern u32 gWhRecvBufferSize;
extern u32 gWhSendBufferSize;
extern u32 gWirelessConnectMode;

s32 WH_ParentConnect(u32 mode, u16 tgid, u16 channel)
{
    gWhRecvBufferSize = 0x80;
    gWhSendBufferSize = 0x20;
    gWirelessConnectMode = mode;
    WH_ChangeSysState(3);
    gWhParentParam.tgid = tgid;
    gWhParentParam.channel = channel;
    gWhParentParam.beaconPeriod = WM_GetDispersionBeaconPeriod();
    gWhParentParam.parentMaxDataSize = 0x1c;
    gWhParentParam.childMaxDataSize = 0xc;
    gWhParentParam.config10 = 1;
    gWhParentParam.config16 = 0;
    gWhParentParam.config12 = 0;
    gWhParentParam.config0e = 1;
    gWhParentParam.keySharingEnabled = (mode == 2) ? 1 : 0;
    switch (mode) {
    case 0:
    case 2:
    case 4:
        return WH_StateInSetParentParam();
    }
    return 0;
}

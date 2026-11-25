#include "types.h"

extern void WH_ChangeSysState(s32 a);
extern u16 WirelessManager_SelectChannelFromMask(u16 a);
extern u16 gWirelessBestChannelMask;
extern u16 gWirelessSelectedChannel;

u16 WH_GetMeasureChannel(void)
{
    WH_ChangeSysState(1);
    gWirelessSelectedChannel = WirelessManager_SelectChannelFromMask(gWirelessBestChannelMask);
    return gWirelessSelectedChannel;
}

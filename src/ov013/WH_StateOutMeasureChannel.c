#include "types.h"

extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern u16 WH_StateInMeasureChannel(u16 a);
extern u16 gWirelessBestChannelMeasurement;
extern u16 gWirelessBestChannelMask;

void WH_StateOutMeasureChannel(u8 *a)
{
    u16 r;
    u16 x;
    u16 y;
    u16 z;
    if (*(u16 *)(a + 2) != 0) {
        WH_SetError(*(u16 *)(a + 2));
        WH_ChangeSysState(9);
        return;
    }
    x = *(u16 *)(a + 0xa);
    z = *(u16 *)(a + 8);
    if (gWirelessBestChannelMeasurement > x) {
        gWirelessBestChannelMeasurement = x;
        gWirelessBestChannelMask = 1 << (z - 1);
    } else if (gWirelessBestChannelMeasurement == x) {
        gWirelessBestChannelMask |= 1 << (z - 1);
    }
    r = WH_StateInMeasureChannel(z + 1);
    if (r == 0x18) {
        WH_ChangeSysState(7);
        return;
    }
    if (r == 2) return;
    WH_ChangeSysState(9);
}

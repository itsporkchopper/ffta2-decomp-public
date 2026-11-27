#include "types.h"
extern s8 gWirelessOverlayStatusBytes[];
s32 Wireless_GetSleepHandshakeState(void)
{
    return gWirelessOverlayStatusBytes[4];
}

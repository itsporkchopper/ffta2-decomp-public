#include "types.h"
extern s8 gWirelessOverlayStatusBytes[];
void Wireless_SetSleepHandshakeState(s8 v)
{
    gWirelessOverlayStatusBytes[4] = v;
}

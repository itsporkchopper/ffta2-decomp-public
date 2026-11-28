#include "types.h"
extern s8 gWirelessOverlayStatusBytes[];
void Wireless_SetSleepHandshakeState(s8 sleepHandshakeState)
{
    gWirelessOverlayStatusBytes[4] = sleepHandshakeState;
}

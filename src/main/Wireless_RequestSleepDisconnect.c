#include "types.h"
extern s8 gWirelessOverlayStatusBytes[];
void Wireless_RequestSleepDisconnect(void)
{
    if (gWirelessOverlayStatusBytes[4] == 0) gWirelessOverlayStatusBytes[4] = 1;
}

#include "types.h"
extern s8 gWirelessOverlayStatusBytes[];
extern void Wireless_BuildSendPacket(void);
void Wireless_TryBuildSendPacket(void)
{
    if (gWirelessOverlayStatusBytes[1] == 0) return;
    Wireless_BuildSendPacket();
}

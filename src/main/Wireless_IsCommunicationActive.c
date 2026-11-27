#include "types.h"
extern s8 gWirelessOverlayStatusBytes[];
s32 Wireless_IsCommunicationActive(void)
{
    return gWirelessOverlayStatusBytes[1];
}

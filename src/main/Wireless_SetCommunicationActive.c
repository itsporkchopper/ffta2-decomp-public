#include "types.h"
extern u8 gWirelessOverlayStatusBytes[];
void Wireless_SetCommunicationActive(u8 v)
{
    gWirelessOverlayStatusBytes[1] = v;
}

#include "types.h"
extern u8 gWirelessOverlayStatusBytes[];
void Wireless_SetCommunicationActive(u8 communicationActive)
{
    gWirelessOverlayStatusBytes[1] = communicationActive;
}

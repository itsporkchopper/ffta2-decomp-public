#include "types.h"

extern u8 gWirelessSendPacket[];

u8 *Wireless_GetSendPacket(void)
{
    return gWirelessSendPacket;
}

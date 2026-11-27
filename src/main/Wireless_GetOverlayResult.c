#include "types.h"
extern s8 gWirelessOverlayStatusBytes[];
s32 Wireless_GetOverlayResult(void)
{
    return gWirelessOverlayStatusBytes[2];
}

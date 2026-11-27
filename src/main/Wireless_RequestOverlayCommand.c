#include "types.h"
extern s8 gWirelessOverlayStatusBytes[];
void Wireless_RequestOverlayCommand(s32 r)
{
    if (gWirelessOverlayStatusBytes[0] == 0) {
        gWirelessOverlayStatusBytes[2] = -1;
        return;
    }
    if (gWirelessOverlayStatusBytes[3] != 0) {
        gWirelessOverlayStatusBytes[2] = -1;
    } else {
        gWirelessOverlayStatusBytes[3] = r;
    }
}

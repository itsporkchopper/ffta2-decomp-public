#include "types.h"

extern s32 gWirelessSharedDataValid[];
extern s32 Wireless_GetSharedData(s32 i);

s32 Wireless_FindChildSharedData(void)
{
    s32 r = 0;
    s32 i = 1;
    goto cond;
body:
    if (gWirelessSharedDataValid[i] != 0) {
        r = Wireless_GetSharedData(i);
    }
    i++;
cond:
    if (i < 0x10) goto body;
    return r;
}

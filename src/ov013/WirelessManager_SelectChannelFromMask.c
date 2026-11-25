#include "types.h"

extern u32 gWirelessRngState;

#pragma opt_lifetimes off
s16 WirelessManager_SelectChannelFromMask(u16 m)
{
    s16 i;
    u16 cnt;
    u32 k;
    s16 last;
    u32 r;
    i = cnt = last = 0;
    goto c1;
b1:
    if (m & (1 << i)) {
        last = i + 1;
        cnt++;
    }
    i++;
c1:
    if (i < 16) goto b1;
    if (cnt <= 1) return last;
    r = gWirelessRngState * 0x10dcd + 0x3039;
    k = ((cnt * (r & 0xff)) << 8) >> 16;
    gWirelessRngState = r;
    i = 0;
    goto c2;
b2:
    if (m & 1) {
        if (k == 0) return i + 1;
        k = (u16)(k - 1);
    }
    m >>= 1;
    i++;
c2:
    if (i < 16) goto b2;
    return 0;
}

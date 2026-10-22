#include "types.h"

extern u32 data_ov013_0213e570;

#pragma opt_lifetimes off
s16 func_ov013_021358f0(u16 m)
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
    r = data_ov013_0213e570 * 0x10dcd + 0x3039;
    k = ((cnt * (r & 0xff)) << 8) >> 16;
    data_ov013_0213e570 = r;
    i = 0;
    goto c2;
b2:
    if (m & 1) {
        if (k == 0) return i + 1;
        k = (u16)(k - 1);
    }
    i++;
    m >>= 1;
c2:
    if (i < 16) goto b2;
    return 0;
}

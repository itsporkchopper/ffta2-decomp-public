#include "types.h"

extern u32 data_ov013_0213e570;

s16 func_ov013_021358f0(u16 m)
{
    s16 last = 0;
    u16 cnt = 0;
    s16 i = 0;
    u16 k;
    u32 r;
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
    k = (cnt * (r & 0xff) << 8) >> 16;
    data_ov013_0213e570 = r;
    i = 0;
    goto c2;
b2:
    if (m & 1) {
        if (k == 0) return i + 1;
        k--;
    }
    i++;
    m >>= 1;
c2:
    if (i < 16) goto b2;
    return 0;
}

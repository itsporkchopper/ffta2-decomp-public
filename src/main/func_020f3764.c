#include "types.h"
extern u8 data_0211b1d0[];
#pragma opt_strength_reduction off
u32 func_020f3764(u32 v, u16 *out)
{
    s32 i;
    if (v == 0xfe) {
        i = 0;
        goto c;
b:
        out[i] = data_0211b1d0[i];
        i++;
c:
        if (i < 6) goto b;
        return 6;
    }
    out[0] = v;
    return 1;
}

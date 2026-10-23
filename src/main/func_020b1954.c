#include "types.h"

extern u32 data_02130fc8[];

s32 func_020b1954(u32 v)
{
    u32 *g = data_02130fc8;
    s32 i = 0;
    goto cond;
body:
    if (g[i] == 0) {
        g[i] = v;
        g[0x38]++;
        return 1;
    }
    i++;
cond:
    if (i < 0x1c) goto body;
    return 0;
}

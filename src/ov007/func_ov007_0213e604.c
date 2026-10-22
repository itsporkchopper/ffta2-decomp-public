#include "types.h"

u32 func_ov007_0213e604(u8 *p, u32 k)
{
    u8 i;
    if (k >= 6) {
        return 6;
    }
    i = 0;
    goto cond;
body:
    {
        u8 *q = p + i * 6;
        if (k == q[3]) {
            return (u32)(q[2] << 24) >> 25;
        }
    }
    i++;
cond:
    if (i < *(volatile u8 *)p) goto body;
    return 6;
}

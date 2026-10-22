#include "types.h"
u32 func_ov007_0213e65c(u8 *p, u32 k)
{
    u8 *b;
    u8 i;
    if (k >= 5) {
        return 7;
    }
    i = 0;
    b = p + 2;
    goto cond;
body:
    {
        u32 v = (u32)(b[i * 6] << 24);
        if (k == v >> 25) {
            return v >> 25;
        }
    }
    i++;
cond:
    if (i < *(volatile u8 *)p) goto body;
    return 6;
}

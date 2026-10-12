#include "types.h"

extern u8 *data_ov005_02138dc0;

#pragma opt_strength_reduction off
u8 *func_ov005_02132fc0(void)
{
    u8 *base;
    int i = 0;
    base = data_ov005_02138dc0 + 0x1b0;
    goto cond;
body:
    {
        int off = i * 10;
        if (*(s8 *)(base + off) == 0) {
            return base + off;
        }
    }
    i++;
cond:
    if (i < 0x30) goto body;
    return 0;
}
#pragma opt_strength_reduction reset

#include "types.h"

extern u8 *data_ov005_02138dc0;

#pragma opt_strength_reduction off
u8 *func_ov005_02132fc0(void)
{
    u8 *base;
    int i;
    base = data_ov005_02138dc0 + 0x1b0;
    i = 0;
    goto cond;
body:
    if (*(s8 *)(base + i * 10) == 0) {
        return base + i * 10;
    }
    i++;
cond:
    if (i < 0x30) goto body;
    return 0;
}
#pragma opt_strength_reduction reset

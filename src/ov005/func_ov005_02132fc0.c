#include "types.h"

extern u8 *data_ov005_02138dc0;

#pragma opt_strength_reduction off
u8 *func_ov005_02132fc0(void)
{
    int i = 0;
    u8 *base = data_ov005_02138dc0 + 0x1b0;
    goto cond;
body:
    {
        u8 *e = i * 10 + base;
        if (*(s8 *)e == 0) {
            return e;
        }
    }
    i++;
cond:
    if (i < 0x30) goto body;
    return 0;
}
#pragma opt_strength_reduction reset

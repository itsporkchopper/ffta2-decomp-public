#include "types.h"
#pragma opt_strength_reduction off
u8 *func_02082a50(u8 *self)
{
    u32 i = 0;
    goto cond;
body:
    if (!(*(u8 *)(self + i * 0x24 + 0xc50f) & 1)) {
        return self + 0xc4f4 + i * 0x24;
    }
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}

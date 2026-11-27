#include "types.h"

#pragma opt_strength_reduction off
u16 MenuWidget_GetPackedChoiceCodeByType(u8 *p, u32 k)
{
    s32 i = 0;
    u8 *q;
    goto cond;
body:
    q = p + i * 6;
    if (k == (u32)(q[2] << 24) >> 25) {
        return *(u16 *)(q + 4);
    }
    i++;
cond:
    if (i < *(volatile u8 *)p) goto body;
    return 0xffff;
}

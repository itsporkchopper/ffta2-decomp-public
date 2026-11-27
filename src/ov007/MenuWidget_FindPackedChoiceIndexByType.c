#include "types.h"

#pragma opt_strength_reduction off
s32 MenuWidget_FindPackedChoiceIndexByType(u8 *p, u32 k)
{
    s32 i = 0;
    goto cond;
body:
    if (k == (u32)((p + 2 + i * 6)[0] << 24) >> 25) {
        return i;
    }
    i++;
cond:
    if (i < *(volatile u8 *)p) goto body;
    return -1;
}

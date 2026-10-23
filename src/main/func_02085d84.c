#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off

extern void func_02009650(u8 *, u8 *, u32);

void func_02085d84(u8 *p)
{
    u8 buf[0x20];
    s32 i = 0;
    s32 j;
    goto ocond;
obody:
    j = 0;
    goto icond;
ibody:
    {
        s32 x = p[(3 - j) + i * 4];
        buf[j + i * 4] = (((u32)x << 28) >> 24) | ((x & 0xf0) >> 4);
        j++;
    }
icond:
    if (j < 4) goto ibody;
    i++;
ocond:
    if (i < 8) goto obody;
    func_02009650(buf, p, 0x20);
}

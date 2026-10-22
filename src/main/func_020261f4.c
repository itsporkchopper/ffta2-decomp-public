#include "types.h"
#pragma opt_strength_reduction off

extern u8 data_02128050[];
extern u8 data_02128051[];
extern u8 data_02128052[];

u32 func_020261f4(u32 a, u8 b, u8 c)
{
    s32 i;
    s32 o;

    if (a == 0 || a > 8) {
        return 0;
    }
    i = 0;
    goto cond;
body:
    o = i * 3;
    if (data_02128050[o] == 0) {
        data_02128050[o] = a;
        data_02128051[o] = b;
        data_02128052[o] = c;
        return 1;
    }
    i++;
cond:
    if (i < 8) goto body;
    return 0;
}

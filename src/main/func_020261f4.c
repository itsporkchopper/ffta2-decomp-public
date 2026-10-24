#include "types.h"
#pragma opt_strength_reduction off

extern u8 data_02128050[][3];
extern u8 data_02128051[][3];
extern u8 data_02128052[][3];

u32 func_020261f4(u32 a, u8 b, u8 c)
{
    s32 i;

    if (a == 0 || a > 8) {
        return 0;
    }
    i = 0;
    goto cond;
body: {
    if (data_02128050[i][0] == 0) {
        data_02128050[i][0] = a;
        data_02128051[i][0] = b;
        data_02128052[i][0] = c;
        return 1;
    }
    }
    i++;
cond:
    if (i < 8) goto body;
    return 0;
}

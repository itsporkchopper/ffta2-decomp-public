#include "types.h"
#pragma opt_strength_reduction off

extern u8 data_02128050[];

u32 EfxPool_AppendAttachmentTile(u32 a, u8 b, u8 c)
{
    s32 i;

    if (a == 0 || a > 8) {
        return 0;
    }
    i = 0;
    goto cond;
body:
    if (data_02128050[i * 3] == 0) {
        data_02128050[i * 3] = a;
        (data_02128050 + 1)[i * 3] = b;
        (data_02128050 + 2)[i * 3] = c;
        return 1;
    }
    i++;
cond:
    if (i < 8) goto body;
    return 0;
}

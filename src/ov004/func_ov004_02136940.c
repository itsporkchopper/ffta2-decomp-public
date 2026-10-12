#include "types.h"
extern u8 *data_ov004_0213e0c8[];
extern s32 func_ov004_021368bc(s32 i);
s32 func_ov004_02136940(void)
{
    s32 n = 0;
    u8 **g = data_ov004_0213e0c8;
    s32 i = 0;
    goto cond;
body:
    {
        s32 v = *(s8 *)(g[2] + i + 0xd8c);
        if (v != 0)
            n += func_ov004_021368bc(v);
    }
    i++;
cond:
    if (i < 5) goto body;
    return n + (*(s32 *)(data_ov004_0213e0c8[2] + 0xcc) - *(s8 *)(data_ov004_0213e0c8[2] + 0x96d));
}

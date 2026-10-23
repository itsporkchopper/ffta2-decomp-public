#include "types.h"
#pragma opt_strength_reduction off

extern u8 data_ov004_0213e0c8[];
extern s8 data_021318a6;
extern s32 func_020e8900(s32);
extern s32 func_020e8b6c(void);

static inline u32 getadd(void)
{
    return (*(u8 **)(*(u8 **)(data_ov004_0213e0c8 + 8) + 0x964))[0x14];
}

void func_ov004_0213cdc4(void)
{
    u32 add = getadd();
    s32 v = func_020e8900(data_021318a6);
    s32 i = 0;
    goto c;
b:
    {
        s32 off = i * 0x118;
        u8 *base = *(u8 **)(data_ov004_0213e0c8 + 8);
        { s32 w = ((s8 *)base)[off + 0x127]; if (w == v) {
            s8 *p = (s8 *)(base + 0x126);
            { s32 q = p[off]; q = q + add; p[off] = q; }
        } }
    }
    i++;
c:
    if (i < func_020e8b6c()) goto b;
}

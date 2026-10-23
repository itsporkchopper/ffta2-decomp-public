#pragma opt_strength_reduction off
#include "types.h"
extern u8 data_021316ec[];
extern u8 data_021316f0[];
extern u32 func_020b4e18(u32 o, u32 m);
extern void func_02009594(void *p, s32 v, s32 n);
static inline BOOL chk(u32 d)
{
    return (func_020b4e18(d, 8) & 0x20) != 0;
}
BOOL func_020e7010(u32 d)
{
    u32 i;
    u32 *q;
    if (chk(d)) {
        return 0;
    }
    i = 0;
    goto cond;
body:
    if (data_021316ec[i * 0x24] == 1 && (q = (u32 *)(data_021316f0 + i * 0x24), *q == d)) {
        func_02009594(data_021316ec + i * 0x24, 0, 0x24);
        return 1;
    }
    i++;
cond:
    if (i < 0xc) {
        goto body;
    }
    return 0;
}

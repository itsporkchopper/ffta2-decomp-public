#include "types.h"

extern u8 *data_02132674[];
extern void func_02007b7c(void *p, u32 n);
extern void func_020057c0(void *p, s32 a, s32 b);

#pragma opt_strength_reduction off
void func_021104a8(u32 a)
{
    s32 i;
    func_02007b7c(data_02132674[a], 0x68);
    i = 0;
    goto cond;
body:
    func_020057c0(data_02132674[a] + i * 8, (((i + 9) << 5) + 12) << 1, 8);
    i++;
cond:
    if (i < 0xd) goto body;
}
#pragma opt_strength_reduction reset

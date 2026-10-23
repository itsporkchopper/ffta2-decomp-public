#include "types.h"
extern u32 func_020cb50c(u32);
extern u32 func_020b4e18(u32, u32);
extern u32 func_0208a674(u32, u32);
extern void func_0208a6a4(u32, u32, u32);
#pragma opt_strength_reduction off
void func_02063674(u32 a, u32 b)
{
    u32 r5, r6;
    s32 i;
    r6 = func_020cb50c(b);
    r5 = func_020b4e18(a, 0x27);
    i = 0;
    goto cond;
body:
    if (func_0208a674(r6, i * 2 + 1) != 0) {
        func_0208a6a4(r5, i, 0);
    }
    i++;
cond:
    if (i < 0x49) goto body;
}

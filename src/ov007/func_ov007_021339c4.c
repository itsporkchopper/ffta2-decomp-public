#include "types.h"

typedef struct E12 { u32 v; u32 b; u32 c; } E12;
extern u32 func_020b4e18(u32 a, u32 b);
extern u32 func_02019f48(u32 a, u32 b);

#pragma opt_strength_reduction off
u8 func_ov007_021339c4(E12 *a)
{
    u32 sum;
    u8 n;
    s32 i;
    i = sum = n = 0;
    goto cond;
body:
    if (a[i].v != 0) {
        sum += func_020b4e18(a[i].v, 0xe);
        n++;
    }
    i++;
cond:
    if (i < 6) goto body;
    return func_02019f48(sum, n);
}
#pragma opt_strength_reduction reset

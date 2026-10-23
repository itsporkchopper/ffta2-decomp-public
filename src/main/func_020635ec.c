#include "types.h"
#pragma opt_strength_reduction off
extern u32 func_020cb50c(u32 k);
extern s32 func_0208a674(u32 a, s32 k);
BOOL func_020635ec(u32 a, u32 b)
{
    u32 c = func_020cb50c(b);
    s32 i;
    s32 x;
    i = 0;
    goto cond;
body:
    x = func_0208a674(a, i);
    if (func_0208a674(c, i * 2) == 0) {
        if (x != 0) return 0;
    }
    i++;
cond:
    if (i < 0x49) goto body;
    return 1;
}

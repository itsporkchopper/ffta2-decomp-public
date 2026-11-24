#include "types.h"
extern s32 func_0205d368(u8 *buf, u32 a, u32 b, u32 c);
#pragma opt_strength_reduction off
s32 Unit_FootprintContainsTile(u32 a, u32 b, u8 c, u8 d, u8 e)
{
    u8 buf[20];
    u8 *p1;
    u8 *p0;
    s32 n = func_0205d368(buf, a, b, c);
    s32 i = 0;
    p1 = buf + 1;
    p0 = buf;
    goto cond;
body:
    if (d == p0[i * 2] && e == p1[i * 2]) return 1;
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
#pragma opt_strength_reduction reset

#include "types.h"
#pragma opt_common_subs off

void func_ov005_02134b74(u16 *buf, s32 a, s32 b, s32 n, s32 pal)
{
    s32 i = a + b * 32; s32 base = n * 4 + 0x300; 
    *(u16 *)((u8 *)buf + i * 2) = base | (pal << 12);
    buf += i;
    buf[1] = (base + 1) | (pal << 12); buf[32] = (base + 2) | (pal << 12); buf[33] = (base + 3) | (pal << 12);
}

#pragma opt_common_subs reset

#include "types.h"
#pragma opt_loop_invariants off
extern u16 Color_Desaturate(u32 c, s32 strength);
void Palette_Desaturate(u16 *dst, u16 *src, s32 strength, u32 n)
{
    u32 i = 0;
    goto cond;
body:
    dst[i] = Color_Desaturate(src[i], (u8)strength);
    i++;
cond:
    if (i < n) goto body;
}

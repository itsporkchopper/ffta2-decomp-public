#include "types.h"
#pragma opt_loop_invariants off
extern u16 Color_Desaturate(u32 c, s32 t);
void Palette_Desaturate(u16 *dst, u16 *src, s32 t, u32 n)
{
    u32 i = 0;
    goto cond;
body:
    dst[i] = Color_Desaturate(src[i], (u8)t);
    i++;
cond:
    if (i < n) goto body;
}

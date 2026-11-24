#include "types.h"
extern u16 Color_PulseTint(u16 c, s32 x);
void Palette_PulseTint(u16 *dst, u16 *src, s32 n, s32 x)
{
    s32 i = 0;
    goto cond;
body:
    dst[i] = Color_PulseTint(src[i], x);
    i++;
cond:
    if (i < n) goto body;
}

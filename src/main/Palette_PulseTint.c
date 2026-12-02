#include "types.h"
extern u16 Color_PulseTint(u16 sourceColor, s32 x);
void Palette_PulseTint(u16 *dst, u16 *src, s32 colorCount, s32 tintColor)
{
    s32 i = 0;
    goto cond;
body:
    dst[i] = Color_PulseTint(src[i], tintColor);
    i++;
cond:
    if (i < colorCount) goto body;
}

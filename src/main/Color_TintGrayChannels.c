#include "types.h"
extern s32 Color_GetGrayLevel(u16 color);
extern u16 Color_ClampChannel(s32 v);
void Color_TintGrayChannels(s32 tintRed, s32 tintGreen, s32 tintBlue, s32 *r, s32 *g, s32 *bl)
{
    s32 grayLevel = Color_GetGrayLevel((u16)(*r | (*g << 5) | (*bl << 10)));
    *r = Color_ClampChannel((grayLevel * tintRed) >> 5);
    *g = Color_ClampChannel((grayLevel * tintGreen) >> 5);
    *bl = Color_ClampChannel((grayLevel * tintBlue) >> 5);
}

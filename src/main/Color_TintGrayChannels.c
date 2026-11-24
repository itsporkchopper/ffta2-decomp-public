#include "types.h"
extern s32 Color_GetGrayLevel(u16 v);
extern u16 Color_ClampChannel(s32 v);
void Color_TintGrayChannels(s32 a, s32 b, s32 c, s32 *r, s32 *g, s32 *bl)
{
    s32 s = Color_GetGrayLevel((u16)(*r | (*g << 5) | (*bl << 10)));
    *r = Color_ClampChannel((s * a) >> 5);
    *g = Color_ClampChannel((s * b) >> 5);
    *bl = Color_ClampChannel((s * c) >> 5);
}

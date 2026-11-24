#include "types.h"
extern u16 Color_ClampChannel(s32 v);
void Color_MultiplyChannels(s32 a, s32 b, s32 c, s32 *r, s32 *g, s32 *bl)
{
    *r = Color_ClampChannel((*r * a) >> 5);
    *g = Color_ClampChannel((*g * b) >> 5);
    *bl = Color_ClampChannel((*bl * c) >> 5);
}

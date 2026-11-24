#include "types.h"
extern u16 Color_ClampChannel(s32 v);
void Color_MultiplyChannels(s32 redFactor, s32 greenFactor, s32 blueFactor, s32 *r, s32 *g, s32 *bl)
{
    *r = Color_ClampChannel((*r * redFactor) >> 5);
    *g = Color_ClampChannel((*g * greenFactor) >> 5);
    *bl = Color_ClampChannel((*bl * blueFactor) >> 5);
}

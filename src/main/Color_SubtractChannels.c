#include "types.h"
extern u16 Color_ClampChannel(s32 v);
void Color_SubtractChannels(s32 redAmount, s32 greenAmount, s32 blueAmount, s32 *r, s32 *g, s32 *bl)
{
    *r = Color_ClampChannel(*r - redAmount);
    *g = Color_ClampChannel(*g - greenAmount);
    *bl = Color_ClampChannel(*bl - blueAmount);
}

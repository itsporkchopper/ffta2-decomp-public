#include "types.h"

extern void Graphics_ConfigureScreenBrightnessFade(u32 a, s32 b, s32 c, s32 d);

void Graphics_FadeToBlack(u32 a, s32 w)
{
    Graphics_ConfigureScreenBrightnessFade(a, 0, -0x10000, w);
}

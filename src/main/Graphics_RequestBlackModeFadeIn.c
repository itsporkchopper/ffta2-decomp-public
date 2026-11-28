#include "types.h"

extern void Graphics_ConfigureScreenBrightnessFade(u32 a, s32 b, s32 c, s32 d);

void Graphics_RequestBlackModeFadeIn(u32 a, s32 w)
{
    Graphics_ConfigureScreenBrightnessFade(a, -0x10000, 0, w);
}

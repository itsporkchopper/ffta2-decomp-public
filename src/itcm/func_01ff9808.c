#include "types.h"
#define LERP(a, b, c, d, sh) (((a >> sh) & 0x1f) + (d * (((b >> sh) & 0x1f) - ((a >> sh) & 0x1f))) / c)
u32 func_01ff9808(s32 a, s32 b, s32 c, s32 d)
{
    s32 r = LERP(a, b, c, d, 0);
    s32 g = LERP(a, b, c, d, 5);
    s32 bl = LERP(a, b, c, d, 10);
    if (r > 0x1f) r = 0x1f;
    if (r < 0) r = 0;
    if (g > 0x1f) g = 0x1f;
    if (g < 0) g = 0;
    if (bl > 0x1f) bl = 0x1f;
    if (bl < 0) bl = 0;
    return r | (g << 5) | (bl << 10);
}

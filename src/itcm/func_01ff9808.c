#include "types.h"
static inline s32 lerp(s32 a, s32 b, s32 c, s32 d, s32 sh)
{
    s32 x = (a >> sh) & 0x1f;
    s32 y = (b >> sh) & 0x1f;
    return x + (d * (y - x)) / c;
}
u32 func_01ff9808(s32 a, s32 b, s32 c, s32 d)
{
    s32 r = lerp(a, b, c, d, 0);
    s32 g = lerp(a, b, c, d, 5);
    s32 bl = lerp(a, b, c, d, 10);
    if (r > 0x1f) r = 0x1f;
    if (r < 0) r = 0;
    if (g > 0x1f) g = 0x1f;
    if (g < 0) g = 0;
    if (bl > 0x1f) bl = 0x1f;
    if (bl < 0) bl = 0;
    return r | (g << 5) | (bl << 10);
}

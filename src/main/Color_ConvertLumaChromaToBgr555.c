#include "types.h"
#pragma opt_propagation off

static inline s32 fxm(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}

u16 Color_ConvertLumaChromaToBgr555(s32 y, s32 u, s32 v, u8 *ro, u8 *go, u8 *bo)
{
    s32 r = y + fxm(v, 0x166f);
    s32 t6 = fxm(v, 0xb6d);
    s32 t7 = fxm(u, 0x581);
    s32 g = y - t7 - t6;
    s32 b = y + fxm(u, 0x1c5a);
    if (r < 0) {
        r = 0;
    } else if (r > 0x1f000) {
        r = 0x1f000;
    }
    *ro = r >> 12;
    if (g < 0) {
        g = 0;
    } else if (g > 0x1f000) {
        g = 0x1f000;
    }
    *go = g >> 12;
    if (b < 0) {
        b = 0;
    } else if (b > 0x1f000) {
        b = 0x1f000;
    }
    *bo = b >> 12;
    return *ro | (*go << 5) | (*bo << 10);
}

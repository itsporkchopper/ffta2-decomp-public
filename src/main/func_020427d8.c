#include "types.h"

extern s32 func_0201f134(u32, s32, u32, u32);

s32 func_020427d8(s32 a)
{
    u32 f;
    s32 m = a;
    f = a < 0 ? 0 : (m = a, 1);
    if (m < 0) m = -m;
    return func_0201f134(5, m, 4, f);
}

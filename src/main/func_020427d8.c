#include "types.h"

extern s32 func_0201f134(u32, s32, u32, u32);

s32 func_020427d8(s32 a)
{
    u32 f;
    if (a < 0) f = 0; else f = 1;
    if (a < 0) {
        a = -a;
    }
    return func_0201f134(5, a, 4, f);
}

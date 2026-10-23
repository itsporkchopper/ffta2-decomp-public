#include "types.h"
extern s32 func_02011d18(s32);
#pragma opt_lifetimes off
u32 func_020ecb28(s32 a, s32 b)
{
    s16 d;
    if (a == b) return a;
    d = b - a;
    if (func_02011d18(d) > 8) { d *= -1; }
    if (d > 0) {
        d = a + 1;
        if (d >= 16) d = d - 16;
        return (u8)d;
    }
    d = a - 1;
    if (d < 0) d = d + 16;
    return (u8)d;
}

#include "types.h"
u8 func_020f2130(u32 a, u32 b)
{
    u8 r;
    if (a == 0 || b == 0) return 0;
    if (a > 12) a = 12;
    if (b > 0x14) b = 0x14;
    r = (a - 1) * 20;
    return r + b;
}

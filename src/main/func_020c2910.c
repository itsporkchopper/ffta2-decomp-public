#include "types.h"
u8 *func_020c2910(u8 *p, s32 x, s32 y)
{
    return p + 0xc + 0x11000 + ((u16)(p[8] * y + x) << 2);
}

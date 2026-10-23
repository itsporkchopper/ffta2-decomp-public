#include "types.h"
extern u32 func_020f0078(u32, u32);
u32 func_020f00f8(s32 a)
{
    s32 v = 0x14 - a;
    return func_020f0078(v / 4 + 0x51, v & 3);
}

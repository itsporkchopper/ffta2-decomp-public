#include "types.h"

extern void func_020835a4(s32 a, s32 b, s32 c, u32 d);

void func_020e8494(u8 *o)
{
    u8 *p = *(u8 **)(*(u8 **)(o + 0x10) + 0x154);
    u32 d;
    if (p == 0 || (d = *(u32 *)(p + 0x1c)) == 0) return;
    func_020835a4(0xd, 0, 0, d);
}

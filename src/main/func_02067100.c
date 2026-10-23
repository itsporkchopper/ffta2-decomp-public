#include "types.h"
extern u8 *func_020b4e18(u32 a, u32 b);
void func_02067100(u32 a, s32 v)
{
    u8 *r = func_020b4e18(a, 1);
    if (r == 0)
        return;
    r[0x3f] &= ~0x20;
    if (v != 0)
        r[0x3f] |= 0x20;
}

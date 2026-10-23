#include "types.h"
extern u8 *func_020b4e18(u32 a, u32 b);
void func_02066fa8(u32 a, u32 b)
{
    u8 *r = func_020b4e18(a, 1);
    if (b != 5)
        return;
    if (r != 0)
        r[0x3f] |= 1;
}

#include "types.h"
extern u8 *Unit_GetProperty(u32 a, u32 b);
void func_020670a8(u32 a)
{
    u8 *r = Unit_GetProperty(a, 1);
    if (r != 0)
        r[0x3f] |= 0x10;
}

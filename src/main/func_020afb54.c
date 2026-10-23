#include "types.h"
void func_020afb54(u8 *o, u32 a, u32 b, u8 c)
{
    *(u32 *)(o + 0x14) = b;
    *(u32 *)(o + 0x18) = a;
    o[0x1c] = c;
}

#include "types.h"

void func_020e5d28(u8 *o, u32 p, u8 n)
{
    if (p != 0 && n != 0) {
        *(u32 *)(o + 0x9c) = p;
        o[0xa1] = n;
    }
}

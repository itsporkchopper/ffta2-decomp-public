#include "types.h"

void func_02004f20(u32 on, u32 a, u32 b, u16 c)
{
    if (on) {
        *(vu16 *)0x400035c = c;
        *(vu16 *)0x4000060 = (*(vu16 *)0x4000060 & ~0x3f40) | ((b << 8) | (a << 6) | 0x80);
    } else {
        *(vu16 *)0x4000060 &= 0xcf7f;
    }
}

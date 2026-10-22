#include "types.h"

void func_02006ba0(s32 n)
{
    u32 *p = (u32 *)0x27fffb0;

    if (n >= 0x60) {
        p++;
        n -= 0x60;
    } else {
        n -= 0x40;
    }
    p[0] |= 0x80000000u >> n;
}

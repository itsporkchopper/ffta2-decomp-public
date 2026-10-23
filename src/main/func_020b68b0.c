#include "types.h"

u16 func_020b68b0(s32 n)
{
    if (n >= 0xfb && n <= 0x10d) {
        return n + 0xa1;
    }
    if (n >= 0x14 && n <= 0x26) {
        return n + 0x188;
    }
    if (n >= 1 && n <= 0x13) {
        return n + 0x19b;
    }
    return 0;
}

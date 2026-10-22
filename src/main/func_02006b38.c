#include "types.h"

s32 func_02006b38(void)
{
    u32 *p = (u32 *)0x27fffb0;
    s32 n;
    s32 r;

    n = __builtin_clz(p[0]);
    if (n != 32) {
        r = 0x40;
    } else {
        p++;
        n = __builtin_clz(p[0]);
        if (n == 32) {
            return -3;
        }
        r = 0x60;
    }
    p[0] &= ~(0x80000000u >> n);
    return r + n;
}

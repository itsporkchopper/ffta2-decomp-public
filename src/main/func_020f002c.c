#include "types.h"
extern u8 *func_020cb3bc();
u32 func_020f002c(u32 a)
{
    u8 *p;
    if (a < 1 || a > 0x19b) return 0;
    p = func_020cb3bc();
    if (p[6] == 1) {
        if (*(u16 *)p != 0x1a) return 1;
    }
    return 0;
}

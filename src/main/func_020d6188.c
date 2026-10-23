#include "types.h"
extern u8 *func_020d4bb0(u32 k);
void func_020d6188(u32 k, u16 c)
{
    u8 *p = func_020d4bb0(k);
    if (p == 0) {
        return;
    }
    p[0] = c & 0x1f;
    p[1] = (c & 0x3e0) >> 5;
    p[2] = (c & 0x7c00) >> 10;
}

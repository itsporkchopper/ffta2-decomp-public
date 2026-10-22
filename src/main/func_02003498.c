#include "types.h"

u32 func_02003498(s32 on)
{
    volatile u16 *p = (volatile u16 *)0x04000004;
    u32 old = *p & 0x10;
    if (on != 0) {
        *p |= 0x10;
    } else {
        *p &= ~0x10;
    }
    return old;
}

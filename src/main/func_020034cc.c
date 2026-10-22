#include "types.h"

u32 func_020034cc(s32 on)
{
    volatile u16 *p = (volatile u16 *)0x04000004;
    u32 old = *p & 0x8;
    if (on != 0) {
        *p |= 0x8;
    } else {
        *p &= ~0x8;
    }
    return old;
}

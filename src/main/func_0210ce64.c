#include "types.h"

void func_0210ce64(u8 *o, s32 n)
{
    if (o == 0) return;
    *(u16 *)(o + 0x86) &= ~(1 << n);
}

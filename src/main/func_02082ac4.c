#include "types.h"
extern u32 func_020415ec(u32, u32);
void func_02082ac4(u8 *self)
{
    u8 *p = *(u8 **)(self + 0xc92c);
    if (p == 0) return;
    p[0x1b] = 0;
    *(u32 *)(self + 0xc92c) = func_020415ec(*(u32 *)(self + 0xc92c), *(u32 *)(self + 0xc92c));
}

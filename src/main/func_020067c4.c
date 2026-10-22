#include "types.h"
extern u8 data_027e0000[];
#pragma opt_propagation off
void func_020067c4(void)
{
    u32 n = 0x400;
    u8 *base = data_027e0000;
    ((u32 *)base)[0xfdf] = 0xfddb597d;
    *(u32 *)(base + 0x3f80 - n) = 0x7bf9dd5b;
}

#include "types.h"

extern u8 data_027e0000[];

void func_020067c4(void)
{
    *(u32 *)(data_027e0000 + 0x3f7c) = 0xfddb597d;
    *(u32 *)(data_027e0000 + 0x3b80) = 0x7bf9dd5b;
}

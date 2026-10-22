#include "types.h"

extern u32 data_0211e99c;
extern u8 data_027e0000[];

#pragma opt_propagation off
void func_020067f8(u32 a)
{
    u32 n = 0x400;
    data_0211e99c = a;
    if (a == 0) {
        return;
    }
    *(u32 *)(a + (data_027e0000 + 0x3f80 - n)) = 0x597dfbd9;
}

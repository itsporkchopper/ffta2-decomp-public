#include "types.h"

extern u32 data_0211e99c;
extern u8 data_027e0000[];

void func_020067f8(u32 a)
{
    data_0211e99c = a;
    if (a == 0) {
        return;
    }
    *(u32 *)(a + (u32)(data_027e0000 + 0x3b80)) = 0x597dfbd9;
}

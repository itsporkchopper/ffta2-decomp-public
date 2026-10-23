#include "types.h"
extern u8 data_027e0000[];
extern char abs_00000400[];
extern u32 data_0211e99c;
void func_020067f8(u32 a)
{
    u32 b;
    data_0211e99c = a;
    if (a == 0) return;
    b = (u32)data_027e0000;
    *(u32 *)(a + (b + 0x3f80 - (u32)abs_00000400)) = 0x597dfbd9;
}

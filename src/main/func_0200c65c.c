#include "types.h"

extern u32 data_0212095c;
extern void func_0200f5d8(u32);
extern void func_0200f5f4(u32);

u32 func_0200c65c(u32 a, u32 msg)
{
    switch (msg) {
    case 9:
        func_0200f5d8((u16)data_0212095c);
        return 0;
    case 10:
        func_0200f5f4((u16)data_0212095c);
        return 0;
    case 1:
        return 4;
    default:
        return 8;
    }
}

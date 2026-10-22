#include "types.h"

extern u32 data_0212095c[];
extern void func_0200c5e8(u32);
extern void func_020102e4(u32, u32, u32, u32, u32, u32, u32);

u32 func_0200c60c(u32 a, u32 b, u32 c, u32 d)
{
    func_020102e4(data_0212095c[1], c, b, d, (u32)func_0200c5e8, a, 1);
    return 6;
}

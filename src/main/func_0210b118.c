#include "types.h"

extern s32 func_0210cd10(u32 a);
extern void func_020b1fdc(u32 a);

u32 func_0210b118(u32 a)
{
    if (a == 0) return 0;
    if (func_0210cd10(a) == 0) return a;
    func_020b1fdc(a);
    return 0;
}

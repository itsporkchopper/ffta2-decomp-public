#include "types.h"

extern void func_02038ad8(s32, s32);

u8 *func_02038c8c(u8 *p)
{
    func_02038ad8(p[1], p[2]);
    return p + 3;
}

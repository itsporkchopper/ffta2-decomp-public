#include "types.h"

extern void func_02038a58(s32);

u8 *func_02038bd0(u8 *p)
{
    func_02038a58(p[1]);
    return p + 2;
}

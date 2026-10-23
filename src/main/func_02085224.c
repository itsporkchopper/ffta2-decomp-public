#include "types.h"

extern void func_02009650(u8 *, void *, u32);

u8 *func_02085224(u8 *base, s32 idx)
{
    u32 v;
    func_02009650(base + 6 + idx * 10, &v, 4);
    return base + v;
}

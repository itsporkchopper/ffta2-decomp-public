#include "types.h"
extern u32 Unit_ResolveSelector(u32);
extern s32 func_020946c4(u32, u32);
s32 func_0209d584(u32 *o, u8 *p)
{
    s32 r = func_020946c4(Unit_ResolveSelector(p[2]), p[3]);
    if (r == 0) return 0x10;
    o[2] = r;
    return 0x1c;
}

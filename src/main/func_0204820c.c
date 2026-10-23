#include "types.h"
extern void func_0204867c(u32 c, s32 *r, s32 *g, s32 *b);
extern s32 func_02002b60(s32 a, s32 b);
u32 func_0204820c(u32 c)
{
    s32 r, g, b;
    s32 v;
    u32 o;
    func_0204867c(c, &r, &g, &b);
    v = func_02002b60(r + g + b, 0x3000);
    o = (v & -0x1000) + (v < 0x800 ? 0 : 0x1000);
    o = (o << 4) >> 16;
    if (o > 0x1f) o = 0x1f;
    return o;
}

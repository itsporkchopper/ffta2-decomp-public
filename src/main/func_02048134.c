#include "types.h"
extern void func_0204867c(u32 c, s32 *r, s32 *g, s32 *b);
#define MUL(x, k) ((s32)(((s64)(x) * (k) + 0x800) >> 12))
u32 func_02048134(u32 c)
{
    s32 r, g, b;
    s32 v, t1, t2, t3;
    u32 o;
    func_0204867c(c, &r, &g, &b);
    t1 = MUL(g, 0x963);
    t2 = MUL(r, 0x4c8);
    t3 = MUL(b, 0x1d5);
    v = t3 + (t2 + t1);
    o = (v & -0x1000) + (v < 0x800 ? 0 : 0x1000);
    o = (o << 4) >> 16;
    if (o > 0x1f) o = 0x1f;
    return o;
}

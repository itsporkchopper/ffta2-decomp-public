#include "types.h"
extern void func_0204867c(u32 c, s32 *r, s32 *g, s32 *b);
static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
u32 func_02048134(u32 c)
{
    s32 r, g, b;
    s32 v;
    u32 o;
    func_0204867c(c, &r, &g, &b);
    v = fxm(g, 0x963);
    v = fxm(r, 0x4c8) + v;
    v = fxm(b, 0x1d5) + v;
    o = (v & -0x1000) + (v < 0x800 ? 0 : 0x1000);
    o = (o << 4) >> 16;
    if (o > 0x1f) o = 0x1f;
    return o;
}

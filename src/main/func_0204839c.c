#include "types.h"
#pragma opt_propagation off
extern void func_0204867c(u32 c, s32 *r, s32 *g, s32 *b);
extern s32 func_02002b60(s32 a, s32 b);
extern s32 func_0204820c(u32 c);
extern s32 func_0204925c();
extern s16 data_02114774[];
static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
u16 func_0204839c(u32 c, u32 x)
{
    s32 r1, g1, b1;
    s32 r0;
    s32 f;
    s32 r;
    s32 b;
    u32 w;
    u16 h;
    s32 g;
    s32 q;
    s32 ang;
    s32 s;
    q = func_0204820c(c);
    r0 = func_0204925c();
    q = q * 30 / 31;
    w = q + r0;
    ang = w % 30;
    ang = (u32)(ang * 0x888000) << 4 >> 16;
    s = data_02114774[(ang >> 4) * 2];
    h = ((fxm(s, 0xd000) + 0x12000) >> 12) & 0x1f;
    f = h << 12;
    func_0204867c(x, &r1, &g1, &b1);
    r = func_02002b60(fxm(f, r1), 0x1f000) >> 12;
    g = func_02002b60(fxm(f, g1), 0x1f000) >> 12;
    b = func_02002b60(fxm(f, b1), 0x1f000) >> 12;
    if (r < 0) {
        r = 0;
    } else if (r > 0x1f) {
        r = 0x1f;
    }
    if (g < 0) {
        g = 0;
    } else if (g > 0x1f) {
        g = 0x1f;
    }
    if (b < 0) {
        b = 0;
    } else if (b > 0x1f) {
        b = 0x1f;
    }
    return r | (g << 5) | (b << 10);
}

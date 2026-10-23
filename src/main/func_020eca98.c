#include "types.h"
typedef struct { s32 x, y, z; } V;
extern void func_02002d30(s32, s32, V *);
extern s32 func_020031a0(s32, s32);
extern s32 func_02002e24(V *);
#pragma opt_propagation off
u8 func_020eca98(s32 a, s32 b)
{
    V v, w;
    u32 r4;
    s32 m;
    u32 lim;
    func_02002d30(b, a, &v);
    w = v;
    w.y = 0;
    r4 = func_020031a0(v.z, v.x);
    m = func_02002e24(&w);
    lim = 0x7fff;
    if (lim <= (u16)(r4 + 0x800)) m = m * (lim - 0x8000);
    r4 = (u16)(func_020031a0(v.y, m) + 0x800);
    return r4 >> 12;
}

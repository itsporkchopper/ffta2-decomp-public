#include "types.h"
extern void func_0206d970(u32);
extern s32 func_02095470(void *, u32, u32, s32, s32, s32, s32);
s32 func_0209d5ec(u8 *o, volatile u8 *p)
{
    s32 r4;
    s32 r;
    s32 a, b, c;
    u32 d, e;
    r4 = (s8)(p[4] & 0x1f);
    func_0206d970(1);
    a = ((p[3] >> 6) & 1) != 0;
    b = ((p[4] >> 5) & 1) != 0;
    c = ((p[3] >> 5) & 1) != 0;
r = func_02095470(o + 0x20, p[2], p[3] & 0x1f, r4, c, b, a);
    if (r == 0) return 0x10;
    *(s32 *)(o + 8) = r;
    return 0x1d;
}

#include "types.h"
#pragma opt_propagation off
#pragma opt_common_subs off
extern void func_0206e018(s32, u8 *, u8 *);
extern s32 func_0206deac(s32);
extern s32 func_020475bc(s32, s32);

extern u32 func_02064510(s32, s32);
extern void func_0206e6ac(s32, u16, s32, u32, s32);
extern void func_0206e248(s32, s32, s32);
void func_0206ca10(s32 a, s32 b, s32 c, s32 d, u16 s0, s32 s1, s32 s2)
{
    u8 q[4];
    s32 x, y;
    u32 t;
    { s32 k = s0 < 0xff; if (k == 0) return; }
    func_0206e018(b, &q[3], &q[2]);
    if (a != 0) {
        func_0206e018(a, &q[1], &q[0]);
    } else {
        q[1] = q[3];
        q[0] = q[2];
    }
    x = (s8)(q[3] - q[1]);
    y = (s8)(q[2] - q[0]);
    if (c != 0) d = func_0206deac(b);
    t = func_02064510(func_020475bc(x, y), d);
    switch (s0 - 0x13) {
    case 0: case 1: case 3: case 4:
        break;
    default:
        t = 0;
    }
    if (s2 != 0) t = (u8)(t | 2);
    func_0206e6ac(b, s0, d, t, 0);
    if (s1 != 0) func_0206e248(b, 0x22, 0);
}

#include "types.h"

extern void func_0202dc34(u8 *o);
extern void func_ov000_01fff638(u8 *p, s32 t);
extern void func_ov000_01fff110(u8 *p, s32 t);
extern s32 func_02036aac(s32 a, s32 b);

#pragma opt_strength_reduction off
#pragma opt_propagation off
u8 *func_02030020(u8 *o, s32 t)
{
    s32 b;
    s32 a;
    u8 *p;
    s32 i;
    s32 z;
    func_0202dc34(o);
    func_ov000_01fff638(o + 0x27c, t);
    func_ov000_01fff638(o + 0x2b0, t);
    func_ov000_01fff110(o + 0x2e4, t);
    i = 0;
    p = o + 0x2f4;
    z = 0;
    a = 0;
    b = 0x54;
    goto c;
bl:
    if (p[i] == 0) {
        *(s32 *)(o + 0x324 + i * 4) = z;
    } else {
        *(s32 *)(o + 0x324 + i * 4) = func_02036aac(a, b);
    }
    i++;
c:
    if (i < 0x20) goto bl;
    return o + 0x3a4;
}

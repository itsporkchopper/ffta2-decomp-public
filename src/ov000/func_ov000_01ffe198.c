#include "types.h"

static inline s32 fxm(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}

extern s32 func_02002b60(s32, s32);

#pragma opt_propagation off
#pragma opt_common_subs off
void func_ov000_01ffe198(s32 c, s32 *m, s32 *o)
{
    s32 q = 0x1000 - c;
    s32 A, B;
    u32 C;
    A = func_02002b60(fxm(q, q), 0x2000);
    B = fxm(q, c) + 0x800;
    C = func_02002b60(fxm(c, c), 0x2000);
    o[0] = fxm(C, m[8]) + (fxm(A, m[0]) + fxm(B, m[4]));
    o[1] = fxm(C, m[9]) + (fxm(A, m[1]) + fxm(B, m[5]));
    o[2] = fxm(C, m[10]) + (fxm(A, m[2]) + fxm(B, m[6]));
}

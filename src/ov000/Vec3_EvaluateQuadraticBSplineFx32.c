#include "types.h"
static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
#define FM(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))
extern s32 FX_Div(s32, s32);
#pragma opt_propagation off
void Vec3_EvaluateQuadraticBSplineFx32(s32 c, s32 *m, s32 *o)
{
    s32 q = 0x1000 - c;
    s32 A, B;
    s32 C;
    s32 ta, tb, tc;
    A = FX_Div(fxm(q, q), 0x2000);
    B = fxm(q, c) + 0x800;
    C = FX_Div(fxm(c, c), 0x2000);
    tb = FM(B, m[4]);
    ta = FM(A, m[0]);
    tc = FM(C, m[8]);
    o[0] = tc + (ta + tb);
    tb = FM(B, m[5]);
    ta = FM(A, m[1]);
    tc = FM(C, m[9]);
    o[1] = tc + (ta + tb);
    tb = FM(B, m[6]);
    ta = FM(A, m[2]);
    tc = FM(C, m[10]);
    o[2] = tc + (ta + tb);
}

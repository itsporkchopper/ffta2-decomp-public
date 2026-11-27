#pragma opt_propagation off
#include "types.h"

static inline s32 fxm(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}
static inline s32 fxw(s64 a, s64 b)
{
    return (s32)((a * b + 0x800) >> 12);
}
extern s16 gFxSinCosFirstQuadrantView[];

s32 *Mtx_BuildRotationYXZ(u32 *ang, s32 *m)
{
    s32 sA = gFxSinCosFirstQuadrantView[((u16)ang[0] >> 4) * 2];
    s32 sB = gFxSinCosFirstQuadrantView[((u16)ang[1] >> 4) * 2];
    s32 sC = gFxSinCosFirstQuadrantView[((u16)ang[2] >> 4) * 2];
    s32 cA = gFxSinCosFirstQuadrantView[((u16)ang[0] >> 4) * 2 + 1];
    s32 cB = gFxSinCosFirstQuadrantView[((u16)ang[1] >> 4) * 2 + 1];
    s32 cC = gFxSinCosFirstQuadrantView[((u16)ang[2] >> 4) * 2 + 1];
    s32 P, T, n, q, q2;
    P = fxm(sA, sB);
    m[0] = fxm(cB, cC) - fxm(P, sC);
    q2 = fxm(cB, sC);
    q = fxm(P, cC);
    {
        s64 sBw = sB, sAw = sA, sCw = sC, cCw = cC, cBw = cB, cAw = cA;
        m[1] = q + q2;
        n = fxw(sBw, cAw);
        m[2] = -n;
        m[3] = 0;
        n = fxw(sCw, cAw);
        m[4] = -n;
        m[5] = fxw(cAw, cCw);
        m[6] = sAw;
        T = fxw(sAw, cBw);
        m[7] = 0;
        m[8] = fxw(sBw, cCw) + fxw(T, sCw);
        m[9] = fxw(sBw, sCw) - fxw(T, cCw);
        m[10] = fxw(cAw, cBw);
        m[11] = 0;
        m[12] = 0;
        m[13] = 0;
        m[14] = 0;
        m[15] = 0x1000;
    }
    return m;
}

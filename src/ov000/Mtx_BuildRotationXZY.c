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

s32 *Mtx_BuildRotationXZY(u32 *ang, s32 *m)
{
    s32 sA = gFxSinCosFirstQuadrantView[((u16)ang[0] >> 4) * 2];
    s32 sB = gFxSinCosFirstQuadrantView[((u16)ang[1] >> 4) * 2];
    s32 sC = gFxSinCosFirstQuadrantView[((u16)ang[2] >> 4) * 2];
    s32 cA = gFxSinCosFirstQuadrantView[((u16)ang[0] >> 4) * 2 + 1];
    s32 cB = gFxSinCosFirstQuadrantView[((u16)ang[1] >> 4) * 2 + 1];
    s32 cC = gFxSinCosFirstQuadrantView[((u16)ang[2] >> 4) * 2 + 1];
    s32 P, T, n, q;
    s32 zero = 0;
    m[0] = fxm(cB, cC);
    m[1] = sC;
    n = fxm(sB, cC);
    m[2] = -n;
    P = fxm(sC, cA);
    m[3] = zero;
    q = fxm(sA, sB);
    {
        s64 cCw = cC, sBw = sB, cAw = cA, sCw = sC, sAw = sA, cBw = cB, Pw = P;
        m[4] = q - fxw(Pw, cBw);
        m[5] = fxw(cAw, cCw);
        m[6] = fxw(Pw, sBw) + fxw(sAw, cBw);
        m[7] = zero;
        T = fxw(sAw, sCw);
        m[8] = fxw(T, cBw) + fxw(sBw, cAw);
        n = fxw(sAw, cCw);
        m[9] = -n;
        q = fxw(cAw, cBw);
        m[10] = q - fxw(T, sBw);
        m[11] = zero;
        m[12] = zero;
        m[13] = zero;
        m[14] = 0;
        m[15] = 0x1000;
    }
    return m;
}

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

s32 *Mtx_BuildRotationXYZ(u32 *ang, s32 *m)
{
    s32 sA = gFxSinCosFirstQuadrantView[((u16)ang[0] >> 4) * 2];
    s32 sB = gFxSinCosFirstQuadrantView[((u16)ang[1] >> 4) * 2];
    s32 sC = gFxSinCosFirstQuadrantView[((u16)ang[2] >> 4) * 2];
    s32 cA = gFxSinCosFirstQuadrantView[((u16)ang[0] >> 4) * 2 + 1];
    s32 cB = gFxSinCosFirstQuadrantView[((u16)ang[1] >> 4) * 2 + 1];
    s32 cC = gFxSinCosFirstQuadrantView[((u16)ang[2] >> 4) * 2 + 1];
    s32 P, T, n;
    P = fxm(sB, cC);
    m[0] = fxm(cB, cC);
    m[4] = fxm(P, sA) - fxm(cA, sC);
    {
        s64 cCw = cC, sBw = sB, cBw = cB, sCw = sC, Pw = P, cAw = cA, sAw = sA;
        m[8] = fxw(Pw, cAw) + fxw(sAw, sCw);
        m[12] = 0;
        T = fxw(sBw, sCw);
        m[1] = fxw(cBw, sCw);
        m[5] = fxw(T, sAw) + fxw(cAw, cCw);
        m[9] = fxw(T, cAw) - fxw(sAw, cCw);
        m[13] = 0;
        n = -(s32)sBw;
        m[2] = n;
        m[6] = fxw(sAw, cBw);
        m[10] = fxw(cAw, cBw);
        m[14] = 0;
        m[3] = 0;
        m[7] = 0;
        m[11] = 0;
        m[15] = 0x1000;
    }
    return m;
}

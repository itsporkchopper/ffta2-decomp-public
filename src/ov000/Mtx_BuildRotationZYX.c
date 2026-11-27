#include "types.h"

static inline s32 fxm(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}

extern const s16 gFxSinCosFirstQuadrantView[];

#pragma opt_propagation off
s32 *Mtx_BuildRotationZYX(u32 *ang, s32 *m)
{
    u32 sA = gFxSinCosFirstQuadrantView[((u16)ang[0] >> 4) * 2];
    u32 sB = gFxSinCosFirstQuadrantView[((u16)ang[1] >> 4) * 2];
    u32 sC = gFxSinCosFirstQuadrantView[((u16)ang[2] >> 4) * 2];
    s32 P, S;
    u32 cA = gFxSinCosFirstQuadrantView[((u16)ang[0] >> 4) * 2 + 1];
    u32 cB = gFxSinCosFirstQuadrantView[((u16)ang[1] >> 4) * 2 + 1];
    u32 cC = gFxSinCosFirstQuadrantView[((u16)ang[2] >> 4) * 2 + 1];
    m[0] = fxm(cB, cC);
    m[4] = -fxm(cB, sC);
    P = fxm(sA, sB);
    m[8] = sB;
    m[8] = sB;
    m[12] = 0;
    m[1] = fxm(cA, sC) + fxm(P, cC);
    m[5] = fxm(cA, cC) - fxm(P, sC);
    m[9] = -fxm(sA, cB);
    m[13] = 0;
    S = fxm(sB, cA);
    m[2] = fxm(sA, sC) - fxm(S, cC);
    m[6] = fxm(sA, cC) + fxm(S, sC);
    m[10] = fxm(cA, cB);
    m[14] = 0;
    m[3] = 0;
    m[7] = 0;
    m[11] = 0;
    m[15] = 0x1000;
    return m;
}

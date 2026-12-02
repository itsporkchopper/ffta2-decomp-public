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
extern const s16 gFxSinCosTable[];

s32 *Mtx_BuildRotationYXZ(u32 *angles, s32 *matrix)
{
    s32 sinAngle0 = gFxSinCosTable[((u16)angles[0] >> 4) * 2];
    s32 sinAngle1 = gFxSinCosTable[((u16)angles[1] >> 4) * 2];
    s32 sinAngle2 = gFxSinCosTable[((u16)angles[2] >> 4) * 2];
    s32 cosAngle0 = gFxSinCosTable[((u16)angles[0] >> 4) * 2 + 1];
    s32 cosAngle1 = gFxSinCosTable[((u16)angles[1] >> 4) * 2 + 1];
    s32 cosAngle2 = gFxSinCosTable[((u16)angles[2] >> 4) * 2 + 1];
    s32 P, T, n, q, q2;
    P = fxm(sinAngle0, sinAngle1);
    matrix[0] = fxm(cosAngle1, cosAngle2) - fxm(P, sinAngle2);
    q2 = fxm(cosAngle1, sinAngle2);
    q = fxm(P, cosAngle2);
    {
        s64 sBw = sinAngle1, sAw = sinAngle0, sCw = sinAngle2, cCw = cosAngle2, cBw = cosAngle1, cAw = cosAngle0;
        matrix[1] = q + q2;
        n = fxw(sBw, cAw);
        matrix[2] = -n;
        matrix[3] = 0;
        n = fxw(sCw, cAw);
        matrix[4] = -n;
        matrix[5] = fxw(cAw, cCw);
        matrix[6] = sAw;
        T = fxw(sAw, cBw);
        matrix[7] = 0;
        matrix[8] = fxw(sBw, cCw) + fxw(T, sCw);
        matrix[9] = fxw(sBw, sCw) - fxw(T, cCw);
        matrix[10] = fxw(cAw, cBw);
        matrix[11] = 0;
        matrix[12] = 0;
        matrix[13] = 0;
        matrix[14] = 0;
        matrix[15] = 0x1000;
    }
    return matrix;
}

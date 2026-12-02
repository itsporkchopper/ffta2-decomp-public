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

s32 *Mtx_BuildRotationXZY(u32 *angles, s32 *matrix)
{
    s32 sinAngle0 = gFxSinCosTable[((u16)angles[0] >> 4) * 2];
    s32 sinAngle1 = gFxSinCosTable[((u16)angles[1] >> 4) * 2];
    s32 sinAngle2 = gFxSinCosTable[((u16)angles[2] >> 4) * 2];
    s32 cosAngle0 = gFxSinCosTable[((u16)angles[0] >> 4) * 2 + 1];
    s32 cosAngle1 = gFxSinCosTable[((u16)angles[1] >> 4) * 2 + 1];
    s32 cosAngle2 = gFxSinCosTable[((u16)angles[2] >> 4) * 2 + 1];
    s32 P, T, n, q;
    s32 zero = 0;
    matrix[0] = fxm(cosAngle1, cosAngle2);
    matrix[1] = sinAngle2;
    n = fxm(sinAngle1, cosAngle2);
    matrix[2] = -n;
    P = fxm(sinAngle2, cosAngle0);
    matrix[3] = zero;
    q = fxm(sinAngle0, sinAngle1);
    {
        s64 cCw = cosAngle2, sBw = sinAngle1, cAw = cosAngle0, sCw = sinAngle2, sAw = sinAngle0, cBw = cosAngle1, Pw = P;
        matrix[4] = q - fxw(Pw, cBw);
        matrix[5] = fxw(cAw, cCw);
        matrix[6] = fxw(Pw, sBw) + fxw(sAw, cBw);
        matrix[7] = zero;
        T = fxw(sAw, sCw);
        matrix[8] = fxw(T, cBw) + fxw(sBw, cAw);
        n = fxw(sAw, cCw);
        matrix[9] = -n;
        q = fxw(cAw, cBw);
        matrix[10] = q - fxw(T, sBw);
        matrix[11] = zero;
        matrix[12] = zero;
        matrix[13] = zero;
        matrix[14] = 0;
        matrix[15] = 0x1000;
    }
    return matrix;
}

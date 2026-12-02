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

s32 *Mtx_BuildRotationXYZ(u32 *angles, s32 *matrix)
{
    s32 sinAngle0 = gFxSinCosTable[((u16)angles[0] >> 4) * 2];
    s32 sinAngle1 = gFxSinCosTable[((u16)angles[1] >> 4) * 2];
    s32 sinAngle2 = gFxSinCosTable[((u16)angles[2] >> 4) * 2];
    s32 cosAngle0 = gFxSinCosTable[((u16)angles[0] >> 4) * 2 + 1];
    s32 cosAngle1 = gFxSinCosTable[((u16)angles[1] >> 4) * 2 + 1];
    s32 cosAngle2 = gFxSinCosTable[((u16)angles[2] >> 4) * 2 + 1];
    s32 P, T, n;
    P = fxm(sinAngle1, cosAngle2);
    matrix[0] = fxm(cosAngle1, cosAngle2);
    matrix[4] = fxm(P, sinAngle0) - fxm(cosAngle0, sinAngle2);
    {
        s64 cCw = cosAngle2, sBw = sinAngle1, cBw = cosAngle1, sCw = sinAngle2, Pw = P, cAw = cosAngle0, sAw = sinAngle0;
        matrix[8] = fxw(Pw, cAw) + fxw(sAw, sCw);
        matrix[12] = 0;
        T = fxw(sBw, sCw);
        matrix[1] = fxw(cBw, sCw);
        matrix[5] = fxw(T, sAw) + fxw(cAw, cCw);
        matrix[9] = fxw(T, cAw) - fxw(sAw, cCw);
        matrix[13] = 0;
        n = -(s32)sBw;
        matrix[2] = n;
        matrix[6] = fxw(sAw, cBw);
        matrix[10] = fxw(cAw, cBw);
        matrix[14] = 0;
        matrix[3] = 0;
        matrix[7] = 0;
        matrix[11] = 0;
        matrix[15] = 0x1000;
    }
    return matrix;
}

#include "types.h"

static inline s32 fxm(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}

extern const s16 gFxSinCosTable[];

#pragma opt_propagation off
s32 *Mtx_BuildRotationZYX(u32 *angles, s32 *matrix)
{
    u32 sinAngle0 = gFxSinCosTable[((u16)angles[0] >> 4) * 2];
    u32 sinAngle1 = gFxSinCosTable[((u16)angles[1] >> 4) * 2];
    u32 sinAngle2 = gFxSinCosTable[((u16)angles[2] >> 4) * 2];
    s32 P, S;
    u32 cosAngle0 = gFxSinCosTable[((u16)angles[0] >> 4) * 2 + 1];
    u32 cosAngle1 = gFxSinCosTable[((u16)angles[1] >> 4) * 2 + 1];
    u32 cosAngle2 = gFxSinCosTable[((u16)angles[2] >> 4) * 2 + 1];
    matrix[0] = fxm(cosAngle1, cosAngle2);
    matrix[4] = -fxm(cosAngle1, sinAngle2);
    P = fxm(sinAngle0, sinAngle1);
    matrix[8] = sinAngle1;
    matrix[8] = sinAngle1;
    matrix[12] = 0;
    matrix[1] = fxm(cosAngle0, sinAngle2) + fxm(P, cosAngle2);
    matrix[5] = fxm(cosAngle0, cosAngle2) - fxm(P, sinAngle2);
    matrix[9] = -fxm(sinAngle0, cosAngle1);
    matrix[13] = 0;
    S = fxm(sinAngle1, cosAngle0);
    matrix[2] = fxm(sinAngle0, sinAngle2) - fxm(S, cosAngle2);
    matrix[6] = fxm(sinAngle0, cosAngle2) + fxm(S, sinAngle2);
    matrix[10] = fxm(cosAngle0, cosAngle1);
    matrix[14] = 0;
    matrix[3] = 0;
    matrix[7] = 0;
    matrix[11] = 0;
    matrix[15] = 0x1000;
    return matrix;
}

#include "types.h"
typedef struct { s32 m[9]; } M33;
void MTX_Concat33(const M33 *leftMatrix, const M33 *rightMatrix, M33 *matrixOut) {
    M33 t;
    M33 *resultMatrix;
    register s32 x, y, z;
    register s32 xx, yy, zz;
    if (matrixOut == rightMatrix) resultMatrix = &t; else resultMatrix = matrixOut;
    x = leftMatrix->m[0];
    y = leftMatrix->m[1];
    z = leftMatrix->m[2];
    resultMatrix->m[0] = (s32)(((s64)x * rightMatrix->m[0] + (s64)y * rightMatrix->m[3] + (s64)z * rightMatrix->m[6]) >> 12);
    resultMatrix->m[1] = (s32)(((s64)x * rightMatrix->m[1] + (s64)y * rightMatrix->m[4] + (s64)z * rightMatrix->m[7]) >> 12);
    xx = rightMatrix->m[2];
    yy = rightMatrix->m[5];
    zz = rightMatrix->m[8];
    resultMatrix->m[2] = (s32)(((s64)x * xx + (s64)y * yy + (s64)z * zz) >> 12);
    x = leftMatrix->m[3];
    y = leftMatrix->m[4];
    z = leftMatrix->m[5];
    resultMatrix->m[5] = (s32)(((s64)x * xx + (s64)y * yy + (s64)z * zz) >> 12);
    resultMatrix->m[4] = (s32)(((s64)x * rightMatrix->m[1] + (s64)y * rightMatrix->m[4] + (s64)z * rightMatrix->m[7]) >> 12);
    xx = rightMatrix->m[0];
    yy = rightMatrix->m[3];
    zz = rightMatrix->m[6];
    resultMatrix->m[3] = (s32)(((s64)x * xx + (s64)y * yy + (s64)z * zz) >> 12);
    x = leftMatrix->m[6];
    y = leftMatrix->m[7];
    z = leftMatrix->m[8];
    resultMatrix->m[6] = (s32)(((s64)x * xx + (s64)y * yy + (s64)z * zz) >> 12);
    resultMatrix->m[7] = (s32)(((s64)x * rightMatrix->m[1] + (s64)y * rightMatrix->m[4] + (s64)z * rightMatrix->m[7]) >> 12);
    xx = rightMatrix->m[2];
    yy = rightMatrix->m[5];
    zz = rightMatrix->m[8];
    resultMatrix->m[8] = (s32)(((s64)x * xx + (s64)y * yy + (s64)z * zz) >> 12);
    if (resultMatrix == &t) *matrixOut = t;
}

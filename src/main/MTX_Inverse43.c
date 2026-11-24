#include "types.h"

typedef struct {
    s32 m[12];
} M43;

extern void FX_InvAsync(s32 v);
extern s32 FX_GetDivResult(void);
extern void MI_Copy48B(const M43 *src, M43 *dst);

s32 MTX_Inverse43(const M43 *src, M43 *dst) {
    M43 tmp;
    M43 *resultMatrix;
    s32 det00, det10, det20;
    s32 determinant;
    s32 inverseDeterminant;
    s32 term, inverseTerm02, inverseTerm11, inverseTerm12, inverseTerm21, inverseTerm22;
    s32 srcM00, srcM01, srcM02, srcM10, srcM11, srcM12, srcM20, srcM21, srcM22;

    if (src == dst) {
        resultMatrix = &tmp;
    } else {
        resultMatrix = dst;
    }
    srcM12 = src->m[5];
    srcM20 = src->m[6];
    srcM10 = src->m[3];
    srcM22 = src->m[8];
    srcM11 = src->m[4];
    srcM21 = src->m[7];
    det00 = ((s64)srcM11 * srcM22 - (s64)srcM12 * srcM21 + 0x800) >> 12;
    srcM02 = src->m[2];
    srcM00 = src->m[0];
    srcM01 = src->m[1];
    det20 = ((s64)srcM10 * srcM21 - (s64)srcM11 * srcM20 + 0x800) >> 12;
    det10 = ((s64)srcM10 * srcM22 - (s64)srcM12 * srcM20 + 0x800) >> 12;
    determinant = ((s64)srcM00 * det00 - (s64)srcM01 * det10 + (s64)srcM02 * det20 + 0x800) >> 12;
    if (determinant == 0) {
        return -1;
    }
    FX_InvAsync(determinant);
    term = ((s64)src->m[1] * src->m[8] - (s64)src->m[7] * src->m[2]) >> 12;
    inverseTerm02 = ((s64)src->m[1] * src->m[5] - (s64)src->m[4] * src->m[2]) >> 12;
    inverseTerm11 = ((s64)src->m[0] * src->m[8] - (s64)src->m[6] * src->m[2]) >> 12;
    inverseTerm12 = ((s64)src->m[0] * src->m[5] - (s64)src->m[3] * src->m[2]) >> 12;
    inverseDeterminant = FX_GetDivResult();
    resultMatrix->m[0] = ((s64)inverseDeterminant * det00) >> 12;
    term = ((s64)inverseDeterminant * term) >> 12;
    resultMatrix->m[1] = -term;
    resultMatrix->m[2] = ((s64)inverseDeterminant * inverseTerm02) >> 12;
    term = ((s64)inverseDeterminant * det10) >> 12;
    resultMatrix->m[3] = -term;
    resultMatrix->m[4] = ((s64)inverseDeterminant * inverseTerm11) >> 12;
    term = ((s64)inverseDeterminant * inverseTerm12) >> 12;
    resultMatrix->m[5] = -term;
    resultMatrix->m[6] = ((s64)inverseDeterminant * det20) >> 12;
    inverseTerm21 = ((s64)src->m[0] * src->m[7] - (s64)src->m[6] * src->m[1]) >> 12;
    term = ((s64)inverseDeterminant * inverseTerm21) >> 12;
    resultMatrix->m[7] = -term;
    inverseTerm22 = ((s64)src->m[0] * src->m[4] - (s64)src->m[3] * src->m[1]) >> 12;
    resultMatrix->m[8] = ((s64)inverseDeterminant * inverseTerm22) >> 12;
    term = ((s64)resultMatrix->m[0] * src->m[9] + (s64)resultMatrix->m[3] * src->m[10] + (s64)resultMatrix->m[6] * src->m[11]) >> 12;
    resultMatrix->m[9] = -term;
    term = ((s64)resultMatrix->m[1] * src->m[9] + (s64)resultMatrix->m[4] * src->m[10] + (s64)resultMatrix->m[7] * src->m[11]) >> 12;
    resultMatrix->m[10] = -term;
    term = ((s64)resultMatrix->m[2] * src->m[9] + (s64)resultMatrix->m[5] * src->m[10] + (s64)resultMatrix->m[8] * src->m[11]) >> 12;
    resultMatrix->m[11] = -term;
    if (resultMatrix == &tmp) {
        MI_Copy48B(&tmp, dst);
    }
    return 0;
}

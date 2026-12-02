#include "types.h"

typedef struct {
    s32 m[4];
} M22;

void MTX_Concat22(const M22 *leftMatrix, const M22 *rightMatrix, M22 *matrixOut) {
    M22 t;
    M22 *d;
    s32 x1, x0, y;

    if (matrixOut == rightMatrix) {
        d = &t;
    } else {
        d = matrixOut;
    }
    y = leftMatrix->m[1];
    x1 = leftMatrix->m[0];
    d->m[0] = ((s64)x1 * rightMatrix->m[0] + (s64)y * rightMatrix->m[2]) >> 12;
    d->m[1] = ((s64)x1 * rightMatrix->m[1] + (s64)y * rightMatrix->m[3]) >> 12;
    x1 = leftMatrix->m[3];
    x0 = leftMatrix->m[2];
    d->m[2] = ((s64)x0 * rightMatrix->m[0] + (s64)x1 * rightMatrix->m[2]) >> 12;
    d->m[3] = ((s64)x0 * rightMatrix->m[1] + (s64)x1 * rightMatrix->m[3]) >> 12;
    if (d == &t) {
        *matrixOut = t;
    }
}

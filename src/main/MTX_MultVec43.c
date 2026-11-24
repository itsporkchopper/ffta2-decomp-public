#include "types.h"

typedef struct {
    s32 x, y, z;
} Vec;

void MTX_MultVec43(const Vec *vec, const s32 *matrix, Vec *dst) {
    s32 x = vec->x;
    s32 y = vec->y;
    s32 z = vec->z;
    dst->x = ((s64)x * matrix[0] + (s64)y * matrix[3] + (s64)z * matrix[6]) >> 12;
    dst->x += matrix[9];
    dst->y = ((s64)x * matrix[1] + (s64)y * matrix[4] + (s64)z * matrix[7]) >> 12;
    dst->y += matrix[10];
    dst->z = ((s64)x * matrix[2] + (s64)y * matrix[5] + (s64)z * matrix[8]) >> 12;
    dst->z += matrix[11];
}

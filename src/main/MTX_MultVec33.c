#include "types.h"
typedef struct { s32 x, y, z; } Vec;
void MTX_MultVec33(const Vec *vector, const s32 *matrix, Vec *out) {
    s32 x = vector->x;
    s32 y = vector->y;
    s32 z = vector->z;
    out->x = ((s64)x * matrix[0] + (s64)y * matrix[3] + (s64)z * matrix[6]) >> 12;
    out->y = ((s64)x * matrix[1] + (s64)y * matrix[4] + (s64)z * matrix[7]) >> 12;
    out->z = ((s64)x * matrix[2] + (s64)y * matrix[5] + (s64)z * matrix[8]) >> 12;
}

#include "types.h"

typedef struct { s32 x, y, z; } VecFx32;

void VEC_MultAdd(s32 k, VecFx32 *scaledVector, VecFx32 *baseVector, VecFx32 *resultOut)
{
    resultOut->x = baseVector->x + (s32)(((s64)k * scaledVector->x) >> 12);
    resultOut->y = baseVector->y + (s32)(((s64)k * scaledVector->y) >> 12);
    resultOut->z = baseVector->z + (s32)(((s64)k * scaledVector->z) >> 12);
}

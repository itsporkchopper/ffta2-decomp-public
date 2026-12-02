#include "types.h"

typedef struct { s32 x, y, z; } VecFx32;

s32 VEC_DotProduct(VecFx32 *firstVector, VecFx32 *secondVector)
{
    s64 productSum = (s64)firstVector->x * secondVector->x + (s64)firstVector->y * secondVector->y + (s64)firstVector->z * secondVector->z;
    return (s32)((productSum + 0x800) >> 12);
}

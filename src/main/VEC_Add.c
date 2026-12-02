#include "types.h"

typedef struct { s32 x, y, z; } VecFx32;

void VEC_Add(VecFx32 *firstVector, VecFx32 *secondVector, VecFx32 *sumOut)
{
    sumOut->x = firstVector->x + secondVector->x;
    sumOut->y = firstVector->y + secondVector->y;
    sumOut->z = firstVector->z + secondVector->z;
}

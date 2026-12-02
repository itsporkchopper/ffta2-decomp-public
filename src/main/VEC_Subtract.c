#include "types.h"

typedef struct { s32 x, y, z; } VecFx32;

void VEC_Subtract(VecFx32 *firstVector, VecFx32 *secondVector, VecFx32 *differenceOut)
{
    differenceOut->x = firstVector->x - secondVector->x;
    differenceOut->y = firstVector->y - secondVector->y;
    differenceOut->z = firstVector->z - secondVector->z;
}

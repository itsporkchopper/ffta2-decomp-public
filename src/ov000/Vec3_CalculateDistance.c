#include "types.h"

typedef struct { s32 x, y, z; } VecFx32;
extern s32 VEC_Distance(VecFx32 *firstVector, VecFx32 *secondVector);

s32 Vec3_CalculateDistance(VecFx32 *firstPoint, VecFx32 *secondPoint)
{
    VecFx32 firstCopy;
    VecFx32 secondCopy;
    s32 x, y, z;
    x = firstPoint->x;
    z = firstPoint->z;
    y = firstPoint->y;
    firstCopy.x = x;
    firstCopy.y = y;
    firstCopy.z = z;
    x = secondPoint->x;
    z = secondPoint->z;
    y = secondPoint->y;
    secondCopy.x = x;
    secondCopy.y = y;
    secondCopy.z = z;
    return VEC_Distance(&firstCopy, &secondCopy);
}

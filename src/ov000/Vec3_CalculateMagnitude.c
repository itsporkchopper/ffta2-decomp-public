#include "types.h"

typedef struct { s32 x, y, z; } VecFx32;
extern s32 VEC_Mag(VecFx32 *vector);

s32 Vec3_CalculateMagnitude(VecFx32 *vector)
{
    VecFx32 vectorCopy;
    s32 x;
    s32 y;
    s32 z;
    x = vector->x;
    z = vector->z;
    y = vector->y;
    vectorCopy.x = x;
    vectorCopy.y = y;
    vectorCopy.z = z;
    return VEC_Mag(&vectorCopy);
}

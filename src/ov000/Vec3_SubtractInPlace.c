#include "types.h"
typedef struct { s32 x, y, z; } V3;

void Vec3_SubtractInPlace(V3 *vectorInOut, V3 *subtrahend)
{
    vectorInOut->x = vectorInOut->x - subtrahend->x;
    vectorInOut->y = vectorInOut->y - subtrahend->y;
    vectorInOut->z = vectorInOut->z - subtrahend->z;
}

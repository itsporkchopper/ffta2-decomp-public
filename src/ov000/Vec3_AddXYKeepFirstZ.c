#include "types.h"
typedef struct { s32 x, y, z; } V3;

void Vec3_AddXYKeepFirstZ(V3 *vectorOut, V3 *firstVector, V3 *xyOffsetVector)
{
    vectorOut->x = firstVector->x + xyOffsetVector->x;
    vectorOut->y = firstVector->y + xyOffsetVector->y;
    vectorOut->z = firstVector->z;
}

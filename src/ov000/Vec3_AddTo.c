#include "types.h"
typedef struct { s32 x, y, z; } V3;

void Vec3_AddTo(V3 *vectorInOut, V3 *addend)
{
    vectorInOut->x = vectorInOut->x + addend->x;
    vectorInOut->y = vectorInOut->y + addend->y;
    vectorInOut->z = vectorInOut->z + addend->z;
}

#include "types.h"
typedef struct { s32 x, y, z; } V3;

void Vec3_SubtractInPlace(V3 *a, V3 *b)
{
    a->x = a->x - b->x;
    a->y = a->y - b->y;
    a->z = a->z - b->z;
}

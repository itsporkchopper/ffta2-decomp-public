#include "types.h"
#define FXM(a, b) ((fx32)(((s64)(a) * (b) + 0x800) >> 12))
typedef struct { s32 x, y, z; } V3;

void Vec3_MultiplyComponentsFx32InPlace(V3 *vectorInOut, V3 *factors)
{
    vectorInOut->x = FXM(vectorInOut->x, factors->x);
    vectorInOut->y = FXM(vectorInOut->y, factors->y);
    vectorInOut->z = FXM(vectorInOut->z, factors->z);
}

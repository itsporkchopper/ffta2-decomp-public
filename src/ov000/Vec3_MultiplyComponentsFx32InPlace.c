#include "types.h"
#define FXM(a, b) ((fx32)(((s64)(a) * (b) + 0x800) >> 12))
typedef struct { s32 x, y, z; } V3;

void Vec3_MultiplyComponentsFx32InPlace(V3 *a, V3 *b)
{
    a->x = FXM(a->x, b->x);
    a->y = FXM(a->y, b->y);
    a->z = FXM(a->z, b->z);
}

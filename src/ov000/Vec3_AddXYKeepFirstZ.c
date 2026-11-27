#include "types.h"
typedef struct { s32 x, y, z; } V3;

void Vec3_AddXYKeepFirstZ(V3 *o, V3 *a, V3 *b)
{
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z;
}

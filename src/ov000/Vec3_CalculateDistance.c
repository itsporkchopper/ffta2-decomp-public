#include "types.h"

typedef struct { s32 x, y, z; } V3;
extern void VEC_Distance(V3 *, V3 *);

void Vec3_CalculateDistance(V3 *a, V3 *b)
{
    V3 x;
    V3 y;
    s32 p, q, r;
    p = a->x;
    r = a->z;
    q = a->y;
    x.x = p;
    x.y = q;
    x.z = r;
    p = b->x;
    r = b->z;
    q = b->y;
    y.x = p;
    y.y = q;
    y.z = r;
    VEC_Distance(&x, &y);
}

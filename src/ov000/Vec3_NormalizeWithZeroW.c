#include "types.h"

typedef struct { s32 x, y, z, w; } V4;
extern void VEC_Normalize(V4 *, V4 *);

void Vec3_NormalizeWithZeroW(V4 *p)
{
    struct { s32 x, y, z; } t;
    s32 a, b, c;
    a = p->x;
    c = p->z;
    b = p->y;
    t.x = a;
    t.y = b;
    t.z = c;
    VEC_Normalize((V4 *)&t, (V4 *)&t);
    p->x = t.x;
    p->y = t.y;
    p->z = t.z;
    p->w = 0;
}

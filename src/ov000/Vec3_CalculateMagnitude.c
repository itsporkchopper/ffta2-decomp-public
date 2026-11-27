#include "types.h"

typedef struct { s32 x, y, z; } V3;
extern void VEC_Mag(V3 *);

void Vec3_CalculateMagnitude(V3 *p)
{
    V3 t;
    s32 a;
    s32 b;
    s32 c;
    a = p->x;
    c = p->z;
    b = p->y;
    t.x = a;
    t.y = b;
    t.z = c;
    VEC_Mag(&t);
}

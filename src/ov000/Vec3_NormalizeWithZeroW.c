#include "types.h"

typedef struct { s32 x, y, z, w; } V4;
extern void VEC_Normalize(V4 *, V4 *);

void Vec3_NormalizeWithZeroW(V4 *vector)
{
    struct { s32 x, y, z; } xyz;
    s32 a, b, c;
    a = vector->x;
    c = vector->z;
    b = vector->y;
    xyz.x = a;
    xyz.y = b;
    xyz.z = c;
    VEC_Normalize((V4 *)&xyz, (V4 *)&xyz);
    vector->x = xyz.x;
    vector->y = xyz.y;
    vector->z = xyz.z;
    vector->w = 0;
}
